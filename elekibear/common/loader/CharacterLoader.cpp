#include <fstream>

#include "CharacterLoader.h"
#include "AssimpLoader.h"


Status CharacterLoader::loadStatus(const std::string& name) {
    Status s{};
    // ファイルを開く
	std::ifstream file(dataPath("status.json"));
    if (!file.is_open()) {
        return s;
    }
    // パース
    json j;
    try {
        file >> j;
    } catch (...) {
        return s;
    }
    // キャラ名が存在するか確認
    if (!j.contains(name)) {
        return s;
    }
    // ステータスを読み込む
    const json& data = j[name];
    s.hp     = data.value("Hp", 0);
	s.maxHp  = s.hp;
    s.ep     = data.value("EP", 0);
	s.maxEp  = s.ep;
    s.atk    = data.value("Atk", 0.0f);
    s.def    = data.value("Def", 0.0f);
	s.spd = data.value("Spd", 0.0f);

    s.standFile = data.value("StandFile", "");
	s.deadFile = data.value("DeadFile", "");
	s.emoteFile = data.value("EmoteFile", "");
	s.skillName = data.value("SkillName", ""); 
	s.magicName = data.value("MagicName", "");
	s.avatorUIFileName = data.value("AvatorUIFileName", "");

    return s;
}



SkillData CharacterLoader::loadSkillData(const std::string& name, AssimpLoader& loader, ModelData& modelData) {

	SkillData s{}; 

    std::ifstream file(dataPath("skills.json"));
    if (!file.is_open()) {
        return s;
    }

    json j;
    try {
        file >> j;
    } catch (...) {
        return s;
    }

    if (!j.contains(name)) {
        return s;
    }

    const json& data = j[name];
    std::string filePath = data.value("Clip", "");
    s.path = filePath;
    s.dmg = data.value("Dmg", 0.0f);
    return s;
}

MagicData CharacterLoader::loadMagicData(const std::string& name, AssimpLoader& loader, ModelData& modelData) {
    MagicData m{}; 
    std::ifstream file(dataPath("magics.json"));
    if (!file.is_open()) {
        return m;
    }
    json j;
    try {
        file >> j;
    } catch (...) {
        return m;
    }
    if (!j.contains(name)) {
        return m;
    }
    const json& data = j[name];
    std::string filePath = data.value("Clip", "");
    m.path = filePath;
    m.dmg = data.value("Dmg", 0.0f);
    m.epCost = data.value("epCost", 20.0f);
    return m;
}


Clip CharacterLoader::loadAnimationData(const std::string& path, AssimpLoader& loader, ModelData& modelData) {
    Clip clip{};

    if (!path.empty()) {
        const std::string clipPath = PathMap::GetPath(path);
        loader.LoadClipData(clipPath, clip, modelData.skeleton);
    }
 
    return clip;
}


