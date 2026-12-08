#include "Animator.h"

#include <array>

Animator::Animator()  {
}

Animator::~Animator() {
}
// キーの列 k の中で、時刻 t を「挟む」2つのキー（番号 a と b）と、その間の割合 f（0?1）を求める
//   例）キーの時刻が [0, 10, 20]、t = 14 のとき
//       b = 時刻が t より大きい、最初のキー ＝ 2（時刻 20）
//       a = b - 1                          ＝ 1（時刻 10）
//       f = (14 - 10) / (20 - 10)          ＝ 0.4   → 「a から b へ、4割進んだ」
template <class K>
static void FindKeys(const std::vector<K>& k, double t, size_t& a, size_t& b, float& f) {
	// キーが 1 つだけ、または最初のキーより前 → 最初のキーをそのまま使う
	if (k.size() == 1 || t <= k.front().time) { a = b = 0; f = 0.0f; return; }
	// 最後のキーより後 → 最後のキーをそのまま使う
	if (t >= k.back().time) { a = b = k.size() - 1; f = 0.0f; return; }

	// 時刻が t より大きい、最初のキーを探す
	b = 1;
	while (k[b].time <= t) ++b;
	a = b - 1;
	f = static_cast<float>((t - k[a].time) / (k[b].time - k[a].time));
}

void Animator::Init(Skeleton* skeleton) {
	_skeleton = skeleton;

	_bind.clear();
	_bind.resize(_skeleton->nodes.size());

	for (size_t i = 0; i < skeleton->nodes.size(); ++i) {
		XMMATRIX rowLocal = XMMatrixTranspose(XMLoadFloat4x4(&skeleton->nodes[i].local)); // Decompose は行ベクトル用
		XMVECTOR s, r, t;
		XMMatrixDecompose(&s, &r, &t, rowLocal);
		XMStoreFloat3(&_bind[i].scale, s);
		XMStoreFloat4(&_bind[i].rotation, r);
		XMStoreFloat3(&_bind[i].position, t);
	}
}

std::array<XMMATRIX, MAX_BONES> Animator::Update(float deltaTime, const Clip& clip) {

	const size_t nodeCount = _skeleton->nodes.size();

	std::vector<TRS> pose = _bind; // 初期姿勢をコピー


	// アニメーションの時間を更新
	_time += deltaTime * static_cast<float>(clip.ticksPerSecond) / 4.0f;
	if (clip.duration > 0.0f) {
		_time = std::fmod(_time, static_cast<float>(clip.duration));
	}

	// ② play が true のときだけ、時間を進めて、動きを当てる
	if (clip.duration > 0.0) {
		_time += deltaTime * static_cast<float>(clip.ticksPerSecond);          // tick 単位
		_time = std::fmod(_time, static_cast<float>(clip.duration));           // ループ

		for (const auto& channel : clip.channels) {
			const int i = channel.nodeIndex;
			if (i < 0 || i >= static_cast<int>(nodeCount)) continue;

			size_t a, b; float f;
			if (!channel.pos.empty()) {
				FindKeys(channel.pos, _time, a, b, f);
				XMStoreFloat3(&pose[i].position, XMVectorLerp(XMLoadFloat3(&channel.pos[a].v), XMLoadFloat3(&channel.pos[b].v), f));
			}
			if (!channel.rot.empty()) {
				FindKeys(channel.rot, _time, a, b, f);
				XMStoreFloat4(&pose[i].rotation, XMQuaternionSlerp(XMLoadFloat4(&channel.rot[a].q), XMLoadFloat4(&channel.rot[b].q), f));
			}
			if (!channel.scale.empty()) {
				FindKeys(channel.scale, _time, a, b, f);
				XMStoreFloat3(&pose[i].scale, XMVectorLerp(XMLoadFloat3(&channel.scale[a].v), XMLoadFloat3(&channel.scale[b].v), f));
			}
		}
	}
	else {
		_time = 0.0f;      // 止まったら、次に再生するとき、最初から始める（T ポーズのまま）
	}

	// ③ ローカル → グローバル（親が先）
	std::vector<XMMATRIX> global(nodeCount);
	for (size_t i = 0; i < nodeCount; ++i) {
		// 行ベクトル用で、拡縮 → 回転 → 移動 を作って、転置して、列ベクトル用にする
		XMMATRIX rowLocal =
			XMMatrixScalingFromVector(XMLoadFloat3(&pose[i].scale)) *
			XMMatrixRotationQuaternion(XMLoadFloat4(&pose[i].rotation)) *
			XMMatrixTranslationFromVector(XMLoadFloat3(&pose[i].position));
		XMMATRIX local = XMMatrixTranspose(rowLocal);

		const int p = _skeleton->nodes[i].parentIndex;
		global[i] = (p >= 0) ? XMMatrixMultiply(global[p], local) : local;   // 根は、local をそのまま使う
	}

	// ④ パレット ＝ 転置（グローバル × offset）
	std::array<XMMATRIX, MAX_BONES> bonePalette{};
	for (auto& m : bonePalette) m = XMMatrixIdentity();

	for (size_t bi = 0; bi < _skeleton->bones.size() && bi < MAX_BONES; ++bi) {
		const auto& bone = _skeleton->bones[bi];
		if (bone.nodeIndex < 0 || bone.nodeIndex >= static_cast<int>(nodeCount)) continue;
		const XMMATRIX offset = XMLoadFloat4x4(&bone.offset);
		bonePalette[bi] = XMMatrixTranspose(XMMatrixMultiply(global[bone.nodeIndex], offset));
	}
	return bonePalette;
}