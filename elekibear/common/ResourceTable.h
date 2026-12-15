#pragma once

#include <string>
#include <vector>
#include <random>



namespace PathMap {
	void Init(const std::string& projName, const std::vector<std::string>& folders);

	void BuildPathMap(const std::string& projName, const std::vector<std::string>& folders);
	std::string GetPath(const std::string& fileName);
	void Clear();
}

namespace FileMap {
  typedef enum {
        PLAYER,
		PLAYER1,
        PLAYER_MAX
    }Player;

    typedef enum {
        ENEMY,
        ENEMY1,
        ENEMY2,
        ENEMY_MAX
    }Enemy;

	void Init();
    void BuildPlayerFileMap();
    void BuildEnemyFileMap();
    std::string GetFileName(const Player player);
    std::string GetFileName(const Enemy enemy);
	void Clear();

    std::vector < FileMap::Enemy > GetRandomEnemyParty(FileMap::Enemy enemy);
	std::vector < FileMap::Player > GetRandomPlayerParty(FileMap::Player player);
}

class RandomGen
{
public:
    static std::mt19937& getEngine()
    {
        static std::random_device rd;
        static std::mt19937 gen(rd());
        return gen;
    }

    static float getRandomFloat()
    {
        std::uniform_real_distribution<float> dist(0.0f, 1.0f);
        return dist(getEngine());
    }

    static int getRandomInt(int min, int max)
    {
        std::uniform_int_distribution<int> dist(min, max);
        return dist(getEngine());
    }
};

