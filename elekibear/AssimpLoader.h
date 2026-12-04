#pragma once

#define NOMINMAX
#include <d3d12.h>
#include <DirectXMath.h>
#include <string>
#include <vector>

#include "Common/struct.h"

struct aiMesh;
struct aiMaterial;
struct aiScene;

class AssimpLoader {
private:
  void LoadMesh(Mesh& dst, const aiMesh* src, bool inverseU, bool inverseV);
	void LoadTexture(const wchar_t* filename, Mesh& dst, const aiMaterial* src, const aiScene* scene);

public:
	bool Load(ImportSettings settings);
};