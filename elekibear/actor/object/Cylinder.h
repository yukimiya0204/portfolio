#pragma once

#include "Actor.h"
#include <chrono>
#include <vector>

class Cylinder : public Actor
{
private:
	static HRESULT result;

	static constexpr int segments = 32;
	static constexpr float radius = 1.0f;
	static constexpr float height = 2.0f;
	XMFLOAT3 _position{ 3.0f, 0.0f, 0.0f };
	float _verticalSpeed = 0.0f;
	std::chrono::steady_clock::time_point _previousUpdate = std::chrono::steady_clock::now();

	std::vector<BaseVertex> vertices;
	std::vector<unsigned short> indices;
	void CreateVertexView() override;
	void CreateIndexView() override;
	void CreateWorldView() override;
	void DescriptorHeapInit() override;

public:
   Cylinder();
	~Cylinder();

	void Init() override;
	void Update(float cameraYaw);
	void Draw() override;
  const XMFLOAT3& GetPosition() const { return _position; }
};