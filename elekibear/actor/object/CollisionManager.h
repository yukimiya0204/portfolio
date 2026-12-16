#pragma once

#include "DirectXMath.h"
#include "DirectXCollision.h"

#include <vector>

using namespace DirectX;

class Actor;
class FBXModel;

class CollisionManager{
private:
	std::vector<BoundingBox*> _boundingBoxes;

public:
	void SetBoundingBox(BoundingBox* box) {
		_boundingBoxes.push_back(box);
	}
	bool CheckCollision(BoundingBox* box);
	void Terminate_vector() { _boundingBoxes.clear(); }
};

extern CollisionManager* g_collisionManager;