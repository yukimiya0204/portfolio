#pragma once

#include "ResourceTable.h"

#include <Windows.h>
#include <DirectXMath.h>
#include <string>
#include <vector>
#include <unordered_map>

using namespace DirectX;

#define MAX_ENEMY_PARTY 5
#define MAX_PLAYER_PARTY 4

struct Screen {
    unsigned int width;
    unsigned int height;
};

struct BaseVertex {
    XMFLOAT3 pos;
    XMFLOAT2 uv;
};

struct BaseVertexColor {
    XMFLOAT3 pos;
    XMFLOAT2 uv;
    XMFLOAT4 color;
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

struct TexUIInfo {
    RECT rect;
	std::wstring path;
};

struct ColorUIInfo {
    RECT rect;
    XMFLOAT4 color;
};

struct BarUIInfo {
    RECT rect;
    XMFLOAT4 color;
    XMFLOAT4 backGroundColor;
};

struct EnemyBarUIInfo {
	RECT rect;
	XMFLOAT4 color;
	XMFLOAT4 backGroundColor;
    const XMFLOAT3* position;
	float height;
	float offsetY = 10.0f;
};


struct PlayerStatusUIInfo {
    ColorUIInfo backGround;
	TexUIInfo avator;
	BarUIInfo hpBar;
    BarUIInfo epBar;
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

struct TextureData {
	std::string hintPath;
	std::vector<unsigned char> bytes;
};

struct Mesh {
    std::vector<Vertex> vertices;
	std::vector<uint32_t> indices;
	uint32_t materialIndex = 0;
    std::string DiffuseMap;    //テクスチャのファイルパス
	int textureIndex = -1;       //テクスチャのインデックス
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
	std::vector<TextureData> textures;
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

//ロード用
struct PlayerCpuData {
	ModelData modelData;
    Clip stand;
	Clip walk;
	Clip run;
	Clip punch;
};

//敵用
struct EnemyCpuData {
    ModelData modelData;
    Clip stand;
    Clip combative;
};

//戦闘用 プレイヤー
struct SkillData {
    std::string path;
    float dmg;
    Clip clip;
};

struct MagicData {
    std::string path;
    float dmg;
	float epCost;
    Clip clip;
    //エフェクト入れる
};

struct Status {
    float hp;
    float maxHp;
    float ep;
    float maxEp;

    float atk;
    float def;
    float spd;

    void Init() {
        hp = 100.0f;
        maxHp = 100.0f;

        ep = 100.0f;
        maxEp = 100.0f;

        atk = 10.0f;
        def = 5.0f;
        spd = 1.0f;
    }

    std::string standFile;
	std::string emoteFile;
	std::string deadFile;
	std::string skillName;
	std::string magicName;

    std::string avatorUIFileName;
};


struct PlayerBattleCpuData {
    ModelData modelData;
    Clip stand;
    Clip emote;
	Clip dead;
    SkillData skill;
	MagicData magic;
	Status status;
	FileMap::Player id;
};


//敵用
struct EnemyBattleCpuData {
    ModelData modelData;
    Clip stand;
	SkillData skill;
	Status status;
    FileMap::Enemy id;
};


struct GameStartCpuData {
    PlayerCpuData player;
    EnemyCpuData enemy;
};

struct BattleCpuData {
    std::vector<PlayerBattleCpuData> players;
    std::vector<EnemyBattleCpuData> enemies;
};

//ターン用
struct Turn {
    bool isAlive;   
    bool isPlayer;
    void* entity;
    float speed;

	bool GetIsAlive() const { return isAlive; }
};


//enum

typedef enum {
	MENU_SCENE,
	START_SCENE,
	BATTLE_SCENE,
	SCENE_MAX
}SceneType;


