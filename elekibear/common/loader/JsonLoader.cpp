// src/common/JsonLoader.cpp
#include "JsonLoader.h"   

std::string JsonLoader::playerToString(const FileMap::Player player) {
    switch(player) {
    case FileMap::PLAYER:  return "PLAYER";
	case FileMap::PLAYER1: return "PLAYER1";
    default:               return "PLAYER";
    }
}

std::string JsonLoader::enemyToString(const FileMap::Enemy enemy) {
    switch (enemy) {
    case FileMap::ENEMY:  return "ENEMY";
    case FileMap::ENEMY1: return "ENEMY1";
    case FileMap::ENEMY2: return "ENEMY2";
    default:              return "ENEMY";
    }
}

FileMap::Player JsonLoader::stringToPlayer(const std::string& str) {
    if (str == "PLAYER") return FileMap::PLAYER;
    if (str == "PLAYER1") return FileMap::PLAYER1;
    return FileMap::PLAYER;
}

FileMap::Enemy JsonLoader::stringToEnemy(const std::string& str) {
    if (str == "ENEMY")  return FileMap::ENEMY;
    if (str == "ENEMY1") return FileMap::ENEMY1;
    if (str == "ENEMY2") return FileMap::ENEMY2;
    return FileMap::ENEMY;
}

// ===================================
// JSONファイルのパスを返す
// ===================================
std::string JsonLoader::dataPath(const std::string& filename) {
    return "common/loader/data/" + filename;
}


