#pragma once

#include "Actor.h"


class Cube : public Actor
{
private:
	static HRESULT result;

	XMFLOAT3 _movePos; //ˆÚ“®À•W

	void CreateVertexView() override;
	void CreateIndexView() override;
	void CreateWorldView() override;
	void DescriptorHeapInit() override;

public:
	Cube();
	~Cube();

	void Init() override;
	void Update() override;
	void Draw() override;
};