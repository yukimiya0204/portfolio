#include "FBXModel.h"

#include "../Application.h"
#include "../Pipeline.h"
#include "../VertexBuffer.h"
#include "../IndexBuffer.h"
#include "../ConstantBuffer.h"

#include <algorithm>



HRESULT FBXModel::result = S_OK;


FBXModel::FBXModel(){
	Init();
}

FBXModel::~FBXModel() {
}

void FBXModel::Init() {
	LoadFBXData();
	result = CreateVertexView();
	if (FAILED(result)) {
		assert(0);
	}

	result = CreateIndexView();
	if (FAILED(result)) {
		assert(0);
	}
	CreateWorldView();
}



void FBXModel::Update(float cameraYaw) {
	constexpr float speed = 5.0f;
	const auto now = std::chrono::steady_clock::now();
	const float deltaTime = std::clamp(std::chrono::duration<float>(now - _previousUpdate).count(), 0.0f, 0.5f);
	_previousUpdate = now;
	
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

void FBXModel::Draw() {
	g_app->GetCmdList()->SetPipelineState(g_app->GetPipeline()->GetModelPSO().Get());
	//座標変換の設定
	g_app->GetCmdList()->SetGraphicsRootConstantBufferView(1, _worldBuffer->GetGPUAddress());
	for (size_t i = 0; i < meshes.size(); ++i) {
		//頂点バッファビューの設定
		g_app->GetCmdList()->IASetVertexBuffers(0, 1, &_vertexBuffers[i]->GetVertexBufferView());
		//インデックスバッファビューの設定
		g_app->GetCmdList()->IASetIndexBuffer(&_indexBuffers[i]->GetIndexBufferView());
		//描画コマンド
		g_app->GetCmdList()->DrawIndexedInstanced(_indexBuffers[i]->GetIndexCount(), 1, 0, 0, 0);
	}
	g_app->GetCmdList()->SetPipelineState(g_app->GetPipeline()->GetNormalPSO().Get());
}


void FBXModel::LoadFBXData() {
	// FBXデータのロード処理をここに実装
	const wchar_t* modelFile = L"Model/Ch15_nonPBR.fbx";

	ImportSettings settings =
	{
		modelFile,
		meshes,
		false,
		false
	};

	AssimpLoader loader;
	if (!loader.Load(settings)) {
		assert(0);
	}
}

HRESULT FBXModel::CreateVertexView() {
	_vertexBuffers.reserve(meshes.size());
	for (size_t i = 0; i < meshes.size(); ++i) {
		auto vb = new VertexBuffer(meshes[i].vertices.size() * sizeof(Vertex), sizeof(Vertex), meshes[i].vertices.data());
		_vertexBuffers.push_back(vb);
	}
	return S_OK;

}

HRESULT FBXModel::CreateIndexView() {
	_indexBuffers.reserve(meshes.size());

	for (size_t i = 0; i < meshes.size(); ++i) {
		auto ib = new IndexBuffer(meshes[i].indices.size() * sizeof(uint32_t), meshes[i].indices.data(), DXGI_FORMAT_R32_UINT);
		_indexBuffers.push_back(ib);
	}

	return S_OK;
}

void FBXModel::CreateWorldView() {
	XMMATRIX matrix = XMMatrixTranslation(_position.x, _position.y, _position.z);
	_worldBuffer = std::make_unique<ConstantBuffer>(sizeof(XMMATRIX), &matrix);
}
