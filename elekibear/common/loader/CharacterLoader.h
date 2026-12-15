#pragma once

#include <string>
#include <vector>

#include "JsonLoader.h"
#include "struct.h"

class AssimpLoader;

class CharacterLoader : public JsonLoader {
public:
	static Status loadStatus(const std::string& name);
    static SkillData loadSkillData(const std::string& name, AssimpLoader& loader, ModelData& modelData);
	static MagicData loadMagicData(const std::string& name, AssimpLoader& loader, ModelData& modelData);
	static Clip loadAnimationData(const std::string& path, AssimpLoader& loader, ModelData& modelData);

};