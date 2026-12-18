#include "ResourceTable.h"
#include "struct.h"

#include <Windows.h>
#include <algorithm>
#include <cassert>
#include <cstring>
#include <unordered_map>

// PathMap implementation
namespace {
	std::unordered_map<std::string, std::string>& fileNameToPath()
	{
		static std::unordered_map<std::string, std::string> map;
		return map;
	}

	void CollectFilesRecursive(
		const std::string& dirPath,
		const std::string& projName,
		std::unordered_map<std::string, std::string>& table)
	{
		const std::string searchPath = dirPath + "\\*";
		WIN32_FIND_DATAA findData{};
		HANDLE hFind = FindFirstFileA(searchPath.c_str(), &findData);

		if (hFind == INVALID_HANDLE_VALUE) {
			return;
		}

		do {
			const char* name = findData.cFileName;

			if (std::strcmp(name, ".") == 0 || std::strcmp(name, "..") == 0) {
				continue;
			}

			const std::string fullPath = dirPath + "\\" + name;
			const bool isDirectory = (findData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0;

			if (isDirectory) {
				CollectFilesRecursive(fullPath, projName, table);
				continue;
			}

			std::string path = fullPath;
			const std::string::size_type projPos = fullPath.find(projName);
			if (projPos != std::string::npos) {
				std::string::size_type start = projPos + projName.size();
				if (start < fullPath.size() && (fullPath[start] == '\\' || fullPath[start] == '/')) {
					++start;
				}
				path = fullPath.substr(start);
			}

			// 区切り文字を '/' に統一し、重複した '//' を '/' に正規化する
			std::replace(path.begin(), path.end(), '\\', '/');
			std::string normalized;
			normalized.reserve(path.size());
			bool prevSlash = false;
			for (char ch : path) {
				if (ch == '/') {
					if (prevSlash) {
						continue;
					}
					prevSlash = true;
				}
				else {
					prevSlash = false;
				}
				normalized.push_back(ch);
			}
			path = std::move(normalized);

			table[name] = path;
		} while (FindNextFileA(hFind, &findData));

		FindClose(hFind);
	}
}

void PathMap::BuildPathMap(const std::string& projName, const std::vector<std::string>& folders) {
	auto& table = fileNameToPath();
	table.clear();

	for (const auto& folder : folders) {
		CollectFilesRecursive(folder, projName, table);
	}
}

void PathMap::Init(const std::string& projName, const std::vector<std::string>& folders) {
	BuildPathMap(projName, folders);
}

void PathMap::Clear() {
	auto& table = fileNameToPath();
	table.clear();
}

std::string PathMap::GetPath(const std::string& fileName) {
	auto& table = fileNameToPath();
	auto it = table.find(fileName);
	if (it == table.end()) {

		OutputDebugStringA(("PathMap::GetPath: File not found: " + fileName + "\n").c_str());
		assert(0);
		return "";
	}
	return it->second;
}


// FileMap implementation
namespace {
  std::unordered_map<FileMap::Player, std::string>& playerToFilePath()
	{
     static std::unordered_map<FileMap::Player, std::string> map;
		return map;
	}

	std::unordered_map<FileMap::Enemy, std::string>& enemyToFilePath()
	{
		static std::unordered_map<FileMap::Enemy, std::string> map;
		return map;
	}
}

void FileMap::BuildPlayerFileMap() {
	auto& table = playerToFilePath();
	table.clear();

	table[NINJA] = ("Ninja.fbx");
 	table[GIRL] = ("Girl.fbx");
}

void FileMap::BuildEnemyFileMap() {
	auto& table = enemyToFilePath();
	table.clear();

	table[ENEMY] = ("Enemy.fbx");
	table[ENEMY1] = ("Enemy1.fbx");
	table[ENEMY2] = ("Enemy2.fbx");
}

void FileMap::Init() {
 BuildPlayerFileMap();
	BuildEnemyFileMap();
}

std::string FileMap::GetFileName(const Player player) {
	auto& table = playerToFilePath();
	auto it = table.find(player);
	if (it == table.end()) {
		return "";
	}
	return it->second;
}

std::string FileMap::GetFileName(const Enemy enemy) {
	auto& table = enemyToFilePath();
	auto it = table.find(enemy);
	if (it == table.end()) {
		return "";
	}
	return it->second;
}

void FileMap::Clear() {
    auto& playerTable = playerToFilePath();
	playerTable.clear();
	auto& enemyTable = enemyToFilePath();
	enemyTable.clear();
}


std::vector < FileMap::Enemy > FileMap::GetRandomEnemyParty(FileMap::Enemy enemy) {
	std::vector<FileMap::Enemy> enemyParty;
   const int maxUniqueEnemies = static_cast<int>(FileMap::ENEMY_MAX);
	int enemyCount = RandomGen::getRandomInt(1, std::min(MAX_ENEMY_PARTY, maxUniqueEnemies));
	
	enemyParty.push_back(enemy); // 最初の敵を追加
	enemyCount--; 
	
   for (size_t i = 0; i < static_cast<size_t>(enemyCount); ++i) {
		FileMap::Enemy enemyType = static_cast<FileMap::Enemy>(RandomGen::getRandomInt(static_cast<int>(FileMap::ENEMY), static_cast<int>(FileMap::ENEMY_MAX - 1)));
        if (std::find(enemyParty.begin(), enemyParty.end(), enemyType) != enemyParty.end()) {
			--i;
			continue;
		}
		enemyParty.push_back(enemyType);
	}
	return enemyParty;
}

std::vector < FileMap::Player > FileMap::GetRandomPlayerParty(FileMap::Player player) {
	std::vector<FileMap::Player> playerParty;
	const int maxUniquePlayers = static_cast<int>(FileMap::PLAYER_MAX);
	int playerCount = 2;
		RandomGen::getRandomInt(1, std::min(MAX_PLAYER_PARTY, maxUniquePlayers));
	
	playerParty.push_back(player); // 最初のプレイヤーを追加
	playerCount--; 
	
  for (size_t i = 0; i < static_cast<size_t>(playerCount); ++i) {
		FileMap::Player playerType = static_cast<FileMap::Player>(RandomGen::getRandomInt(static_cast<int>(FileMap::NINJA), static_cast<int>(FileMap::PLAYER_MAX - 1)));
		if (std::find(playerParty.begin(), playerParty.end(), playerType) != playerParty.end()) {
			--i;
			continue;
		}
		playerParty.push_back(playerType);
	}
	return playerParty;
}