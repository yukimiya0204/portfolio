#include "Botton.h"

#include "Application.h"
#include "Pipeline.h"
#include "BaseTex.h"

#include "VertexBuffer.h"
#include "IndexBuffer.h"
#include "DescriptorHeap.h"

HRESULT Botton::result = S_OK;

Botton::Botton() {
}

Botton::~Botton() {

}

void Botton::Init(BottonInfo* buttonInfo) {
	_buttonInfo = buttonInfo;
	//頂点バッファの作成
	result = CreateVertexView();
	result = CreateVertexViewScaled();
	//インデックスバッファの作成
	result = CreateIndexView();
	
	_texture = std::make_unique<BaseTex>(_buttonInfo->path);
   _texture->Init();
	DescriptorHeapInit();
}

void Botton::Update() {
	//マウスがボタンの範囲内にあるか判定
	if (_mousePos.x >= _buttonInfo->rect.left && _mousePos.x <= _buttonInfo->rect.right &&
		_mousePos.y >= _buttonInfo->rect.top && _mousePos.y <= _buttonInfo->rect.bottom) {
		_buttonInfo->isHovered = true;
	}
	else {
		_buttonInfo->isHovered = false;
    }

	BaseVertex vertices[] = {
		{ {static_cast<float>(_buttonInfo->rect.left), static_cast<float>(_buttonInfo->rect.top), 0.0f}, {0.0f, 0.0f} },
		{ {static_cast<float>(_buttonInfo->rect.left), static_cast<float>(_buttonInfo->rect.bottom), 0.0f}, {0.0f, 1.0f} },
		{ {static_cast<float>(_buttonInfo->rect.right), static_cast<float>(_buttonInfo->rect.top), 0.0f}, {1.0f, 0.0f} },
		{ {static_cast<float>(_buttonInfo->rect.right), static_cast<float>(_buttonInfo->rect.bottom), 0.0f}, {1.0f, 1.0f} }
	};

	BaseVertex verticesScaled[] = {
		{ {static_cast<float>(_buttonInfo->rect.left) * (1 - _scaleFactor), static_cast<float>(_buttonInfo->rect.top) * (1 - _scaleFactor), 0.0f}, {0.0f, 0.0f} },
		{ {static_cast<float>(_buttonInfo->rect.left) * (1 - _scaleFactor), static_cast<float>(_buttonInfo->rect.bottom) * (1 + _scaleFactor), 0.0f}, {0.0f, 1.0f} },
		{ {static_cast<float>(_buttonInfo->rect.right) * (1 + _scaleFactor), static_cast<float>(_buttonInfo->rect.top) * (1 - _scaleFactor), 0.0f}, {1.0f, 0.0f} },
		{ {static_cast<float>(_buttonInfo->rect.right) * (1 + _scaleFactor), static_cast<float>(_buttonInfo->rect.bottom) * (1 + _scaleFactor), 0.0f}, {1.0f, 1.0f} }
	};

	_vertexBuffer->UpdateBuffer(vertices, sizeof(vertices));
	_vertexBufferScaled->UpdateBuffer(verticesScaled, sizeof(verticesScaled));
}

void Botton::Draw() {
	//頂点バッファビューの設定
	if(_buttonInfo->isHovered)
		g_app->GetCmdList()->IASetVertexBuffers(0, 1, &_vertexBufferScaled->GetVertexBufferView());
	else
		g_app->GetCmdList()->IASetVertexBuffers(0, 1, &_vertexBuffer->GetVertexBufferView());

	//インデックスバッファビューの設定
	g_app->GetCmdList()->IASetIndexBuffer(&_indexBuffer->GetIndexBufferView());
	//テクスチャ
	auto srvHeap = _descriptorHeap->GetDescriptorHeap();
	g_app->GetCmdList()->SetDescriptorHeaps(1, &srvHeap);
	g_app->GetCmdList()->SetGraphicsRootDescriptorTable(4, _descriptorHeap->GetDescriptorHandles()[0]->_gpuHandle);
	//描画コマンド
	g_app->GetCmdList()->DrawIndexedInstanced(_indexBuffer->GetIndexCount(), 1, 0, 0, 0);
}

void Botton::Terminate() {

}

HRESULT Botton::CreateVertexView() {
	//頂点データの定義
    BaseVertex vertices[] = {
		{ {static_cast<float>(_buttonInfo->rect.left), static_cast<float>(_buttonInfo->rect.top), 0.0f}, {0.0f, 0.0f} },	// 左上
		{ {static_cast<float>(_buttonInfo->rect.left), static_cast<float>(_buttonInfo->rect.bottom), 0.0f}, {0.0f, 1.0f} },	// 左下
		{ {static_cast<float>(_buttonInfo->rect.right), static_cast<float>(_buttonInfo->rect.top), 0.0f}, {1.0f, 0.0f} },	// 右上
		{ {static_cast<float>(_buttonInfo->rect.right), static_cast<float>(_buttonInfo->rect.bottom), 0.0f}, {1.0f, 1.0f} }	// 右下
	};

 _vertexBuffer = std::make_unique<VertexBuffer>(sizeof(vertices), sizeof(BaseVertex), vertices, true);
	return result;
}

HRESULT Botton::CreateVertexViewScaled() {
	//頂点データの定義
    BaseVertex vertices[] = {
		{ {static_cast<float>(_buttonInfo->rect.left) * (1 - _scaleFactor), static_cast<float>(_buttonInfo->rect.top) * (1 - _scaleFactor), 0.0f}, {0.0f, 0.0f} },		// 左上
		{ {static_cast<float>(_buttonInfo->rect.left) * (1 - _scaleFactor), static_cast<float>(_buttonInfo->rect.bottom) * (1 + _scaleFactor), 0.0f}, {0.0f, 1.0f} },	// 左下
		{ {static_cast<float>(_buttonInfo->rect.right) * (1 + _scaleFactor), static_cast<float>(_buttonInfo->rect.top) * (1 - _scaleFactor), 0.0f}, {1.0f, 0.0f} },		// 右上
		{ {static_cast<float>(_buttonInfo->rect.right) * (1 + _scaleFactor), static_cast<float>(_buttonInfo->rect.bottom) * (1 + _scaleFactor), 0.0f}, {1.0f, 1.0f} }		// 右下
	};

   _vertexBufferScaled = std::make_unique<VertexBuffer>(sizeof(vertices), sizeof(BaseVertex), vertices, true);
	return result;
}


HRESULT Botton::CreateIndexView() {
	//インデックスデータの定義
	unsigned short bottonIndices[] = {
		0, 1, 2, 1, 3, 2 
	};

	_indexBuffer = std::make_unique<IndexBuffer>(sizeof(bottonIndices), bottonIndices, DXGI_FORMAT_R16_UINT);
	return result;
}

void Botton::DescriptorHeapInit() {
	_descriptorHeap = std::make_unique<DescriptorHeap>(1);
	_descriptorHeap->Init();
	_descriptorHeap->Register(_texture.get());
}