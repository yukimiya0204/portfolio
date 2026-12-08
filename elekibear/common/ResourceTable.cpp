#include "ResourceTable.h"

#include <Windows.h>
#include <algorithm>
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

			// ‹æØ‚è•¶Žš‚ð '/' ‚É“ˆê‚µAd•¡‚µ‚½ '//' ‚ð '/' ‚É³‹K‰»‚·‚é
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
		return "";
	}
	return it->second;
}


// FileMap implementation
namespace {
	std::unordered_map<FileMap::Character, std::string>& characterToFilePath()
	{
		static std::unordered_map<FileMap::Character, std::string> map;
		return map;
	}
}

void FileMap::BuildFileMap() {
	auto& table = characterToFilePath();
	table.clear();

	table[PLAYER] = ("player.fbx");
	table[ENEMY] = ("enemy.fbx");
}

void FileMap::Init() {
	BuildFileMap();
}

std::string FileMap::GetFileName(const Character character) {
	auto& table = characterToFilePath();
	auto it = table.find(character);
	if (it == table.end()) {
		return "";
	}
	return it->second;
}

void FileMap::Clear() {
	auto& table = characterToFilePath();
	table.clear();
}





