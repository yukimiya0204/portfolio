#pragma once

#include <string>
#include <vector>


namespace PathMap {
	void Init(const std::string& projName, const std::vector<std::string>& folders);

	void BuildPathMap(const std::string& projName, const std::vector<std::string>& folders);
	std::string GetPath(const std::string& fileName);
	void Clear();
}

namespace FileMap {
	typedef enum {
		PLAYER,
		ENEMY
	}Character;

	void Init();
	void BuildFileMap();
	std::string GetFileName(const Character character);
	void Clear();
}