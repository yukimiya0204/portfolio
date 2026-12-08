#pragma once

#include "Actor.h"

class Floor : public Actor
{
private :
	static HRESULT result;

	void CreateVertexView() override;
	void CreateIndexView() override;
	void CreateWorldView() override;
	void DescriptorHeapInit() override;

public:
	Floor();
	~Floor();

	void Init() override;
	void Update() override;
	void Draw() override;
};