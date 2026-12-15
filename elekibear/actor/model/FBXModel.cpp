#include "FBXModel.h"

#include "Application.h"
#include "Pipeline.h"
#include "VertexBuffer.h"
#include "IndexBuffer.h"
#include "ConstantBuffer.h"
#include "DescriptorHeap.h"
#include "BaseTex.h"
#include "Animator.h"
#include "common/ResourceTable.h"

#include <algorithm>
#include <array>
#include <cctype>
#include <filesystem>

namespace fs = std::filesystem;


HRESULT FBXModel::result = S_OK;



FBXModel::FBXModel(){
}

FBXModel::~FBXModel() {
}


float FBXModel::WrapAngle(float angle) {
	while (angle < -XM_PI) angle += XM_2PI;
	while (angle > XM_PI) angle -= XM_2PI;
	return angle;
}

void FBXModel::Init(FileMap::Enemy character) {

}


void FBXModel::Update(float cameraYaw) {
}

void FBXModel::Draw() {
}




HRESULT FBXModel::CreateVertexView() {
	_vertexBuffers.reserve(_modelData.meshes.size());
	for (size_t i = 0; i < _modelData.meshes.size(); ++i) {
		auto vb = new VertexBuffer(_modelData.meshes[i].vertices.size() * sizeof(Vertex), sizeof(Vertex), _modelData.meshes[i].vertices.data());
		_vertexBuffers.push_back(vb);
	}
	return S_OK;

}

HRESULT FBXModel::CreateIndexView() {
	_indexBuffers.reserve(_modelData.meshes.size());

	for (size_t i = 0; i < _modelData.meshes.size(); ++i) {
		auto ib = new IndexBuffer(_modelData.meshes[i].indices.size() * sizeof(uint32_t), _modelData.meshes[i].indices.data(), DXGI_FORMAT_R32_UINT);
		_indexBuffers.push_back(ib);
	}

	return S_OK;
}

void FBXModel::CreateWorldView() {
	XMMATRIX matrix = XMMatrixTranslation(_position.x, _position.y, _position.z);
	_worldBuffer = std::make_unique<ConstantBuffer>(sizeof(XMMATRIX), &matrix);
}

void FBXModel::DescriptorHeapInit() {
	_descriptorHeap = std::make_unique<DescriptorHeap>(_descriptorHeapNum);
	_descriptorHeap->Init();

	for (size_t i = 0; i < _modelData.meshes.size(); ++i) {
		BaseTex* tex = nullptr;
		if (_modelData.meshes[i].DiffuseMap.empty()) {
			tex = new BaseTex(L"");
		}
		else {
			tex = new BaseTex(_modelData.meshes[i].DiffuseMap);
		}
       tex->Init();
		auto handle = _descriptorHeap->Register(tex);
	}
}

void FBXModel::CreateBoundingBox() {

	float minX = std::numeric_limits<float>::max();
	float minY = std::numeric_limits<float>::max();
	float minZ = std::numeric_limits<float>::max();
	float maxX = std::numeric_limits<float>::lowest();
	float maxY = std::numeric_limits<float>::lowest();
	float maxZ = std::numeric_limits<float>::lowest();

	for (int i = 0; i < _modelData.meshes.size(); ++i) {
		for (int j = 0; j < _modelData.meshes[i].vertices.size(); ++j) {
			const auto& vertex = _modelData.meshes[i].vertices[j];
			minX = std::min(minX, vertex.Position.x);
			minY = std::min(minY, vertex.Position.y);
			minZ = std::min(minZ, vertex.Position.z);
			maxX = std::max(maxX, vertex.Position.x);
			maxY = std::max(maxY, vertex.Position.y);
			maxZ = std::max(maxZ, vertex.Position.z);
		}
	}
	XMFLOAT3 center((minX + maxX) / 2.0f, (minY + maxY) / 2.0f, (minZ + maxZ) / 2.0f);
	XMFLOAT3 extents((maxX - minX) / 5.0f, (maxY - minY) / 2.0f, (maxZ - minZ) / 2.0f);

	_boundingBox = BoundingBox(center, extents);
}

