#pragma once

class Timer {
public:
	Timer(float duration) : _duration(duration) {}
	void Update(float dt) { if (!_finished) { _elapsed += dt; _finished = _elapsed >= _duration; } }
	void Reset() { _elapsed = 0.0f; _finished = false; }
	bool IsFinished() const { return _finished; }
private:
	float _duration;
	float _elapsed = 0.0f;
	bool _finished = false;
};