#include "Cylinder.h"

#include "Application.h"
#include "ColorTex.h"
#include "VertexBuffer.h"
#include "IndexBuffer.h"
#include "ConstantBuffer.h"
#include "DescriptorHeap.h"


#include <algorithm>
#include <cmath>

HRESULT Cylinder::result = S_OK;

Cylinder::Cylinder() : Actor()
{
	Init();
}

Cylinder::~Cylinder() {
}

void Cylinder::Init() {
	CreateVertexView();
	CreateIndexView();
	CreateWorldView();

	_colorTex = std::make_unique<ColorTex>(0x0000FFFF);
	DescriptorHeapInit();
}

void Cylinder::Update(float cameraYaw) {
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
	} else {
		_position.y = nextY;
	}

	*_worldBuffer->GetPtr<XMMATRIX>() = XMMatrixTranslation(_position.x, _position.y, _position.z);
}

void Cylinder::Draw() {
	//座標変換の設定
	g_app->GetCmdList()->SetGraphicsRootConstantBufferView(1, _worldBuffer->GetGPUAddress());
	
	 //頂点バッファビューの設定
	g_app->GetCmdList()->IASetVertexBuffers(0, 1, &_vertexBuffer->GetVertexBufferView());
	//インデックスバッファビューの設定
	g_app->GetCmdList()->IASetIndexBuffer(&_indexBuffer->GetIndexBufferView());
	//テクスチャの設定
	auto whiteSrvHeap = _descriptorHeap->GetDescriptorHeap();
	g_app->GetCmdList()->SetDescriptorHeaps(1, &whiteSrvHeap);
	g_app->GetCmdList()->SetGraphicsRootDescriptorTable(4, _descriptorHeap->GetDescriptorHandles()[0]->_gpuHandle);

	//描画コマンド
	g_app->GetCmdList()->DrawIndexedInstanced(_indexBuffer->GetIndexCount(), 1, 0, 0, 0);
}

void Cylinder::CreateVertexView() {
	vertices.clear();
	for(int i = 0; i <= segments; ++i) {
		float angle = (2.0f * XM_PI * i) / segments;
		float x = radius * cosf(angle);
		float z = radius * sinf(angle);
		vertices.push_back({ XMFLOAT3(x, 0.0f, z), XMFLOAT2((float)i / segments, 1.0f) }); // 底面
		vertices.push_back({ XMFLOAT3(x, height, z), XMFLOAT2((float)i / segments, 0.0f) }); // 上面
	}

	vertices.push_back({ XMFLOAT3(0.0f, 0.0f, 0.0f), XMFLOAT2(0.5f, 1.0f) }); // 底面の中心
	vertices.push_back({ XMFLOAT3(0.0f, height, 0.0f), XMFLOAT2(0.5f, 0.0f) }); // 上面の中心

	_vertexBuffer = std::make_unique<VertexBuffer>(
		vertices.size() * sizeof(BaseVertex), 
		sizeof(BaseVertex), 
		vertices.data());

	_boundingBox.Center = XMFLOAT3(0.0f, height / 2.0f, 0.0f);
	_boundingBox.Extents = XMFLOAT3(radius, height / 2.0f, radius);

}

void Cylinder::CreateIndexView() {
	indices.clear();	
	for (int i = 0; i < segments; ++i)
	{
		const auto b0 = static_cast<unsigned short>(2 * i);
		const auto t0 = static_cast<unsigned short>(2 * i + 1);
		const auto b1 = static_cast<unsigned short>(2 * i + 2);
		const auto t1 = static_cast<unsigned short>(2 * i + 3);

		indices.insert(indices.end(), { b0, t0, b1, b1, t0, t1 });
	}

	for(int i = 0; i < segments; ++i) {
		const auto a = static_cast<unsigned short>(2 * i);
		const auto b = static_cast<unsigned short>(2 * i + 2);

       indices.insert(indices.end(), { static_cast<unsigned short>(2 * (segments + 1)), a, b });
	}	

	for(int i = 0; i < segments; ++i) {
		const auto a = static_cast<unsigned short>(2 * i + 1);
		const auto b = static_cast<unsigned short>(2 * i + 3);
        indices.insert(indices.end(), { static_cast<unsigned short>(2 * (segments + 1) + 1), b, a });
	}
	_indexBuffer = std::make_unique<IndexBuffer>(
		indices.size() * sizeof(unsigned short), 
		indices.data(),
		DXGI_FORMAT_R16_UINT);
}

void Cylinder::CreateWorldView() {
	XMMATRIX matrix = XMMatrixTranslation(_position.x, _position.y, _position.z);

	_worldBuffer = std::make_unique<ConstantBuffer>(sizeof(XMMATRIX), &matrix);
}


void Cylinder::DescriptorHeapInit() {
	_descriptorHeap = std::make_unique<DescriptorHeap>(_descriptorHeapNum);
	auto handle = _descriptorHeap->Register(_colorTex.get());
}