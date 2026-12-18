#pragma once

#include "../Scene.h"

#include <atomic>
#include <chrono>
#include <future>

class VertexBuffer;
class IndexBuffer;

class LoadingScene : public Scene
{
public:
    LoadingScene();
    ~LoadingScene() override;

    void GameInit() ;
	void BattleInit();

    void Update() override;
    void Draw() override;
    void Terminate() override;

    bool willBeGameStart = false;
    bool willBeBattle = false;
private:
	static GameStartCpuData LoadGameStartCpuData(std::atomic<float>& progress);
    static BattleCpuData LoadBattleCpuData(std::atomic<float>& progress);
    void DrawProgressBar(float _progress);
	void UpdateBarSetting();

	void CreateIndexView();

	std::unique_ptr<VertexBuffer> _vertexBuffer;
	std::unique_ptr<IndexBuffer> _indexBuffer;  

	std::atomic<float> _progress{ 0.0f };
	std::future<GameStartCpuData> _gameFuture;
	std::future<BattleCpuData> _battleFuture;
    std::chrono::steady_clock::time_point _loadingStart;
    float _minLoadingSeconds = 0.5f;
    constexpr static float _gameLoadSize = 8.0f;
    constexpr static float _playerBattleLoadSize = 11.0f;
    constexpr static float _enemyBattleLoadSize = 7.0f;

    struct BarVertex {
        DirectX::XMFLOAT3 position;
        DirectX::XMFLOAT2 uv;
        DirectX::XMFLOAT4 color;
	};

    //Œã‚Å•ª‚¯‚é
	float barX1, barY1, barX2, barY2, barXp, barWidth, barHeight;

};
