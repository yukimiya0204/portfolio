#include "OperationUI.h"

#include "Application.h"
#include "Pipeline.h"
#include "BaseTex.h"

#include "VertexBuffer.h"
#include "IndexBuffer.h"
#include "DescriptorHeap.h"

#include <assert.h>

OperationUI::OperationUI(std::string fileName, int index)
	: _fileName(fileName), _index(index) {
}

OperationUI::~OperationUI() {
}

void OperationUI::Init() {

	result = CreateVertexView();
	if (FAILED(result)) assert(0);

	result = CreateIndexView();
	if (FAILED(result)) assert(0);

	_texture = std::make_unique<BaseTex>(PathMap::GetPath(_fileName));
	_texture->Init();
	UI::DescriptorHeapInit();
}

void OperationUI::Update() {
	const float screenWidth = static_cast<float>(g_app->GetWindowWidth());
	const float screenHeight = static_cast<float>(g_app->GetWindowHeight());
	blank = screenWidth / 100.0f;

	XMFLOAT2 leftTop = { (screenWidth / 12.0f) * (_index + 1) + blank * (_index), screenHeight * 9.0f / 10.0f };
	_opWidth = screenWidth / 12.0f;
	_opHeight = screenHeight / 12.0f;


	BaseVertex vertices[] = {
		{ {leftTop.x, leftTop.y, 0.0f}, {0.0f, 0.0f} },		// 左上
		{ {leftTop.x, leftTop.y + _opHeight, 0.0f}, {0.0f, 1.0f} },	// 左下
		{ {leftTop.x + _opWidth, leftTop.y, 0.0f}, {1.0f, 0.0f} },		// 右上
		{ {leftTop.x + _opWidth, leftTop.y + _opHeight, 0.0f}, {1.0f, 1.0f} }		// 右下
	};

	_vertexBuffer->UpdateBuffer(vertices, sizeof(vertices));
}

void OperationUI::Draw() {
	g_app->GetCmdList()->IASetVertexBuffers(0, 1, &_vertexBuffer->GetVertexBufferView());
	g_app->GetCmdList()->IASetIndexBuffer(&_indexBuffer->GetIndexBufferView());

	auto srvHeap = _descriptorHeap->GetDescriptorHeap();
	g_app->GetCmdList()->SetDescriptorHeaps(1, &srvHeap);
	g_app->GetCmdList()->SetGraphicsRootDescriptorTable(4, _descriptorHeap->GetDescriptorHandles()[0]->_gpuHandle);
	
	g_app->GetCmdList()->DrawIndexedInstanced(_indexBuffer->GetIndexCount(), 1, 0, 0, 0);
}


void OperationUI::Terminate() {
}

HRESULT OperationUI::CreateVertexView() {
	const float screenWidth = static_cast<float>(g_app->GetWindowWidth());
	const float screenHeight = static_cast<float>(g_app->GetWindowHeight());
	blank = screenWidth / 100.0f;

	XMFLOAT2 leftTop = { (screenWidth / 12.0f) * (_index + 1) + blank * (_index), screenHeight * 9.0f / 10.0f };
	_opWidth = screenWidth / 12.0f;
	_opHeight = screenHeight / 12.0f;


	BaseVertex vertices[] = {
		{ {leftTop.x, leftTop.y, 0.0f}, {0.0f, 0.0f} },		// 左上
		{ {leftTop.x, leftTop.y + _opHeight, 0.0f}, {0.0f, 1.0f} },	// 左下
		{ {leftTop.x + _opWidth, leftTop.y, 0.0f}, {1.0f, 0.0f} },		// 右上
		{ {leftTop.x + _opWidth, leftTop.y + _opHeight, 0.0f}, {1.0f, 1.0f} }		// 右下
	};

	_vertexBuffer = std::make_unique<VertexBuffer>(sizeof(vertices), sizeof(BaseVertex), vertices, true);
	return result;
}

