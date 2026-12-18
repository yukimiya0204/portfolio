#pragma once

#include <memory>
#include <d3d12.h>

class BaseTex;
class VertexBuffer;
class IndexBuffer;
class DescriptorHeap;


class UI	
{
protected:
	float _windowWidth = 0.0f;
	float _windowHeight = 0.0f;

	static HRESULT result;

	std::unique_ptr<BaseTex> _texture;
	std::unique_ptr<DescriptorHeap> _descriptorHeap;

	//頂点 
	std::unique_ptr<VertexBuffer> _vertexBuffer;

	//インデックス
	std::unique_ptr<IndexBuffer> _indexBuffer;

	virtual HRESULT CreateVertexView();
	virtual HRESULT CreateIndexView();
	virtual void DescriptorHeapInit();
	virtual void Update_Rect();

public:
	UI();
	~UI();
	void Init();
	void Update();
	void Draw();
	void Terminate();
};
