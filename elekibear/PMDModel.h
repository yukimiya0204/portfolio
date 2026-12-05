#pragma once

#include "Actor.h"


#include <chrono>
#include <vector>

class Pipeline;

class PMDModel : public Actor
{
private:
	static HRESULT result;

	XMFLOAT3 _position{ 3.0f, 0.0f, 0.0f };
	float _verticalSpeed = 0.0f;

	std::chrono::steady_clock::time_point _previousUpdate = std::chrono::steady_clock::now();
	//PMD構造体
	static constexpr size_t pmdVertexSize = 38; //頂点一つ当たりのバイト数
	unsigned int _vertexCount = 0; //頂点数
	unsigned int _indexCount = 0; //インデックス数

	//頂点配列
	std::vector<unsigned char> _pmdVertices;
	//インデックス配列
	std::vector<unsigned short> _pmdIndices;
	
	//PMDデータのロード関数
	void LoadPMDData(const std::string& pmdFilePath);
	//Actorクラスの仮想関数のオーバーライド
	void CreateVertexView() override;
	void CreateIndexView() override;
	void CreateWorldView() override;


public:
	PMDModel();
	~PMDModel();
	void Init() override;
	void Update(float cameraYaw);
	void Draw() override;
	const XMFLOAT3& GetPosition() const { return _position; }
};