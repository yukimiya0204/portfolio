#pragma once

#include <d3d12.h>
#include <DirectXMath.h>
#include <string>
#include <vector>
#include <unordered_map>

#include "Common/struct.h"

struct aiMesh;
struct aiMaterial;
struct aiScene;

struct aiScene;
struct aiNode;
struct aiAnimation;

#define MAX_BONES 512

using OffsetMap = std::unordered_map<std::string, XMFLOAT4X4>;

class AssimpLoader {
private:
	
	OffsetMap offsetsMap;	
	void LoadOffsetsMap(const aiScene* scene);
	void BuildNodes(const aiNode* n, int parent, Skeleton& skeleton);

public:
	AssimpLoader() = default;
	~AssimpLoader() = default;

	void LoadModelData(const std::string& path, ModelData& modelData);
	void LoadClipData(const std::string& path, Clip& clip, Skeleton& skeleton);

	static std::string GetPath(const std::string& path);
};