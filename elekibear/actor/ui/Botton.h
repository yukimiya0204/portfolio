#pragma once

#include "common/struct.h"

#include <Windows.h>
#include <DirectXMath.h>
#include <wrl.h>

class BaseTex;
class VertexBuffer;
class IndexBuffer;
class DescriptorHeap;

using Microsoft::WRL::ComPtr;

class Botton
{
	private:
		static HRESULT result;

		std::unique_ptr<BaseTex> _texture;
		std::unique_ptr<DescriptorHeap> _descriptorHeap;

		BottonInfo* _buttonInfo;
		XMFLOAT2 _mousePos;

		float _scaleFactor = 0.05; //拡大率

		//頂点 
		//拡大前
		std::unique_ptr<VertexBuffer> _vertexBuffer;
		//拡大後
		std::unique_ptr<VertexBuffer> _vertexBufferScaled;

		//インデックス
		std::unique_ptr<IndexBuffer> _indexBuffer;

		HRESULT CreateVertexView();
		HRESULT CreateVertexViewScaled();
		HRESULT CreateIndexView();
		void DescriptorHeapInit();

	public:
        Botton();
		~Botton();
       void Init(BottonInfo* buttonInfo);
		void Update();
		void Draw();
		void Terminate();

		void SetMousePos(XMFLOAT2 mousePos) { _mousePos = mousePos; }
		bool IsHovered() const { return _buttonInfo->isHovered; }
	
};
