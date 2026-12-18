#include "CollisionManager.h"

#include "Actor.h"
#include "FBXModel.h"


CollisionManager* g_collisionManager = nullptr;


bool CollisionManager::CheckCollision(BoundingBox* box) {
	if (!box) return false;

	for(size_t i = 0; i < _boundingBoxes.size(); ++i) {
		if (_boundingBoxes[i] == box) continue;
		if(box->Intersects(*_boundingBoxes[i])) {
			return true;
		}
	}

	return false; 
}

