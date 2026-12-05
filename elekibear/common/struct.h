#pragma once

#pragma once

#include <Windows.h>
#include <DirectXMath.h>
#include <string>
#include <vector>

using namespace DirectX;

struct Screen {
    unsigned int width;
    unsigned int height;
};

struct BaseVertex {
    XMFLOAT3 pos;
    XMFLOAT2 uv;
};

struct WorldData {
    XMMATRIX world;
    XMFLOAT3 movePos;
};

struct SceneData {
    XMMATRIX view;
    XMMATRIX proj;
    XMFLOAT3 eye;
};

struct BottonInfo {
    RECT rect;
    XMFLOAT2 size;
    XMFLOAT4 color;
    std::wstring path;
    bool isHovered;
    bool isClicked;
};

struct PMDHeader {
    float version;
    char modelName[20];
    char comment[256];
};

struct PMDVertex {
    XMFLOAT3 pos;
    XMFLOAT3 normal;
    XMFLOAT2 uv;
    unsigned short boneIndex[2];
    unsigned char boneWeight;
    unsigned char edgeFlag;
};

//Load用
struct Vertex {
	XMFLOAT3 Position;
	XMFLOAT3 Normal;
    XMFLOAT2 UV;
	XMFLOAT3 Tangent;
	XMFLOAT4 Color;

	uint32_t BoneIndices[4];
    float BoneWeights[4];
};

struct Mesh {
    std::vector<Vertex> vertices;
	std::vector<uint32_t> indices;
	uint32_t materialIndex = 0;
    std::string DiffuseMap;    //テクスチャのファイルパス
};

//骨格
struct Node {
    std::string name;
	int parentIndex = -1;
    XMFLOAT4X4 local;
	int boneIndex = -1;
};  

struct Bone {
    std::string name;
	int nodeIndex  = -1;
	XMFLOAT4X4 offset;
};

struct Skeleton {
    std::vector<Node> nodes;
    std::vector<Bone> bones;
	std::unordered_map<std::string, int> nodeByName;
};

struct ModelData {
    std::vector<Mesh> meshes;
	Skeleton skeleton;
};

//アニメーション
struct VecKey { 
    double time;
    XMFLOAT3 v;
};

struct QuatKey {
    double time;
    XMFLOAT4 q;
};

struct Channel {
	int nodeIndex;
	std::vector<VecKey> pos, scale;
	std::vector<QuatKey> rot;
};

struct Clip {
    std::string name;
	double duration;
	double ticksPerSecond;
	std::vector < Channel > channels;
};

struct ImportSettings
{
    const wchar_t* filename = nullptr;
    std::vector<Mesh>& meshes;
	bool inverseU = false;
	bool inverseV = false;
};


