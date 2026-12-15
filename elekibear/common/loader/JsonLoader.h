#pragma once

#include <string>
#include "json.hpp"

#include "ResourceTable.h"

using json = nlohmann::json;

class JsonLoader {
public:
    static std::string playerToString(FileMap::Player player);
    static std::string enemyToString(FileMap::Enemy enemy);
    static FileMap::Player stringToPlayer(const std::string& str);
    static FileMap::Enemy stringToEnemy(const std::string& str);
protected:
    static std::string dataPath(const std::string& filename);
};


