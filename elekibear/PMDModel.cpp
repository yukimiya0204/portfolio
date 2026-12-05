#include "PMDModel.h"

#include "Application.h"
#include "Pipeline.h"
#include "VertexBuffer.h"
#include "IndexBuffer.h"
#include "ConstantBuffer.h"

#include <algorithm>

HRESULT PMDModel::result = S_OK;

PMDModel::PMDModel() : Actor()
{
	Init();
}

PMDModel::~PMDModel() {
}

void PMDModel::LoadPMDData(const std::string& pmdFilePath) {
	// PMDデータのロード処理をここに実装
	// ファイルを開き、ヘッダ情報や頂点データを読み込む
	char signature[3];
   PMDHeader _pmdHeader;

	auto fp = fopen(pmdFilePath.c_str(), "rb");
	
	fread(signature, sizeof(signature), 1, fp);
	fread(&_pmdHeader, sizeof(_pmdHeader), 1, fp);

	// 頂点
	fread(&_vertexCount, sizeof(_vertexCount), 1, fp);

	_pmdVertices.resize(_vertexCount * pmdVertexSize);
	fread(&_pmdVertices[0], _pmdVertices.size(), 1, fp);

	// インデックス
	fread(&_indexCount, sizeof(_indexCount), 1, fp);
	_pmdIndices.resize(_indexCount);
	fread(&_pmdIndices[0], _pmdIndices.size() * sizeof(unsigned short), 1, fp);
	

	fclose(fp);
}

void PMDModel::Init() {
	// PMDデータのロード
	LoadPMDData("PMDModel/初音ミク.pmd");
	CreateVertexView();
	CreateIndexView();
	CreateWorldView();
}

void PMDModel::Update(float cameraYaw) {
	const auto now = std::chrono::steady_clock::now();
	const float deltaTime = std::clamp(std::chrono::duration<float>(now - _previousUpdate).count(), 0.0f, 0.05f);
	_previousUpdate = now;

	constexpr float speed = 3.0f;
	const XMVECTOR forward = XMVectorSet(std::sin(cameraYaw), 0.0f, std::cos(cameraYaw), 0.0f);
	const XMVECTOR right = XMVectorSet(std::cos(cameraYaw), 0.0f, -std::sin(cameraYaw), 0.0f);
	XMVECTOR move = XMVectorZero();
	if (GetAsyncKeyState('W') & 0x8000) move = XMVectorAdd(move, forward);
	if (GetAsyncKeyState('S') & 0x8000) move = XMVectorSubtract(move, forward);
	if (GetAsyncKeyState('D') & 0x8000) move = XMVectorAdd(move, right);
	if (GetAsyncKeyState('A') & 0x8000) move = XMVectorSubtract(move, right);
	if (XMVectorGetX(XMVector3LengthSq(move)) > 0.0f) {
		const XMVECTOR step = XMVectorScale(XMVector3Normalize(move), speed * deltaTime);
		XMStoreFloat3(&_position, XMVectorAdd(XMLoadFloat3(&_position), step));
	}

	constexpr float floorHalfSize = 100.0f;
	const bool aboveFloor = std::abs(_position.x) <= floorHalfSize && std::abs(_position.z) <= floorHalfSize;
	_verticalSpeed -= 9.8f * deltaTime;
	const float nextY = _position.y + _verticalSpeed * deltaTime;
	if (aboveFloor && _position.y >= 0.0f && nextY <= 0.0f) {
		_position.y = 0.0f;
		_verticalSpeed = 0.0f;
	}
	else {
		_position.y = nextY;
	}

	*_worldBuffer->GetPtr<XMMATRIX>() = XMMatrixTranslation(_position.x, _position.y, _position.z);
}

void PMDModel::Draw() {
	g_app->GetCmdList()->SetPipelineState(g_app->GetPipeline()->GetPlayerPSO().Get());
	// PMDモデルの描画処理をここに実装
	g_app->GetCmdList()->SetGraphicsRootConstantBufferView(1, _worldBuffer->GetGPUAddress());

	//頂点バッファビューの設定
	g_app->GetCmdList()->IASetVertexBuffers(0, 1, &_vertexBuffer->GetVertexBufferView());

	//インデックスバッファビューの設定
	g_app->GetCmdList()->IASetIndexBuffer(&_indexBuffer->GetIndexBufferView());

	//描画コマンド
	g_app->GetCmdList()->DrawIndexedInstanced(_indexCount, 1, 0, 0, 0);
	g_app->GetCmdList()->SetPipelineState(g_app->GetPipeline()->GetNormalPSO().Get());
}	

void PMDModel::CreateVertexView() {
	_vertexBuffer = std::make_unique<VertexBuffer>(_vertexCount * pmdVertexSize, pmdVertexSize, _pmdVertices.data());
}

void PMDModel::CreateIndexView() {
	_indexBuffer = std::make_unique<IndexBuffer>(_indexCount * sizeof(unsigned short), _pmdIndices.data(), DXGI_FORMAT_R16_UINT);

}

void PMDModel::CreateWorldView()
{
	XMMATRIX matrix  = XMMatrixTranslation(_position.x, _position.y, _position.z);
	
	_worldBuffer = std::make_unique<ConstantBuffer>(sizeof(XMMATRIX), &matrix);
}

