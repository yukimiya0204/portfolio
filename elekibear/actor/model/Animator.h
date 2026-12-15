#pragma once

#include "common/struct.h"

#include <array>
#include <DirectXMath.h>


#define MAX_BONES 512

struct TRS {
	XMFLOAT3 position;
	XMFLOAT4 rotation;
	XMFLOAT3 scale;
};

class Animator {
private:
	Skeleton* _skeleton;
	float _time = 0.0f;
	std::vector<TRS> _bind;
public:
	Animator();
	~Animator();
	void Init(Skeleton* skeleton);
	std::array<XMMATRIX, MAX_BONES> Update(float deltaTime, const Clip& clip, bool loop);
	void Reset() { _time = 0.0f; }
	bool IsFinished(const Clip& clip) const { return _time >= clip.duration; }
};
