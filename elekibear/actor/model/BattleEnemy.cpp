#include "BattleEnemy.h"

#include "Application.h"
#include "SceneManager.h"
#include "BattleScene.h"
#include "BattleCamera.h"
#include "BattlePlayer.h" 
#include "Pipeline.h"
#include "VertexBuffer.h"
#include "IndexBuffer.h"
#include "ConstantBuffer.h"
#include "DescriptorHeap.h"
#include "BaseTex.h"
#include "Animator.h"
#include "Skill.h"
#include "TurnManager.h"

#include <algorithm>
#include <array>
#include <limits>

HRESULT BattleEnemy::result = S_OK;

BattleEnemy::BattleEnemy() {
}

BattleEnemy::~BattleEnemy() {
}

void BattleEnemy::Init(FileMap::Enemy character, EnemyBattleCpuData cpuData, int index) {
    if (index == 0 || index == g_sceneManager->GetBattleScene()->GetEnemies().size() - 1)
    {
        _position = XMFLOAT3(250.0f * (index - 2.0), 0.0f, 280.0f);
    }
    else
    {
        _position = XMFLOAT3(250.0f * (index - 2.0), 0.0f, 300.0f);
    }
	_homePosition = _position;
	_id = cpuData.id;
	_homeYaw = _yaw;

    _modelData = cpuData.modelData;
    _clipStand = cpuData.stand;
	_status = cpuData.status;
	_skill = new Skill();
	_skill->Init(cpuData.skill, &_status);

    _animator = std::make_unique<Animator>();
    _animator->Init(&_modelData.skeleton);
    Init_BonePallete();

    result = CreateVertexView();
    if (FAILED(result)) {
        assert(0);
    }

    result = CreateIndexView();
    if (FAILED(result)) {
        assert(0);
    }
    CreateWorldView();
    DescriptorHeapInit();

    float _minX = std::numeric_limits<float>::max();
    float _minY = std::numeric_limits<float>::max();
    float _maxX = std::numeric_limits<float>::lowest();
    float _maxY = std::numeric_limits<float>::lowest();

    for (int i = 0; i < _modelData.meshes.size(); ++i) {
        for (int j = 0; j < _modelData.meshes[i].vertices.size(); ++j) {
            _minX = std::min(_minX, _modelData.meshes[i].vertices[j].Position.x);
            _minY = std::min(_minY, _modelData.meshes[i].vertices[j].Position.y);
            _maxX = std::max(_maxX, _modelData.meshes[i].vertices[j].Position.x);
            _maxY = std::max(_maxY, _modelData.meshes[i].vertices[j].Position.y);
        }
    }

    _width = (_maxX - _minX ) * _scale;
    _height = (_maxY - _minY ) * _scale;
}

void BattleEnemy::Init(FileMap::Enemy character) {
    (void)character;
    assert(0);
}

void BattleEnemy::Update(float cameraYaw) {
    const float deltaTime = Update_DeltatimeCalc();

    Update_ActReservation();

    if(isAttacking)
    {
        Update_Skill(deltaTime);
        if (canDamage) {_skill->Update(_targetPlayer->GetStatus()); canDamage = false; }
	}else if(!canAct && !isAttacking)
    {
        Update_StandAnim(deltaTime);
	}

    Update_Gravity(deltaTime);

    *_worldBuffer->GetPtr<XMMATRIX>() = 
        XMMatrixScaling(_scale, _scale, _scale) * 
        XMMatrixRotationY(_yaw) * 
        XMMatrixTranslation(_position.x, _position.y, _position.z);
}

void BattleEnemy::Draw() {
    g_app->GetCmdList()->SetPipelineState(g_app->GetPipeline()->GetModelPSO().Get());
    g_app->GetCmdList()->SetGraphicsRootConstantBufferView(1, _worldBuffer->GetGPUAddress());
    g_app->GetCmdList()->SetGraphicsRootConstantBufferView(3, _bonePaletteBuffer->GetGPUAddress());
    Draw_Model();
    g_app->GetCmdList()->SetPipelineState(g_app->GetPipeline()->GetNormalPSO().Get());
}

void BattleEnemy::Init_BonePallete() {
    std::array<XMMATRIX, MAX_BONES> bonePalette{};
    for (auto& m : bonePalette) {
        m = XMMatrixIdentity();
    }
    _bonePaletteBuffer = std::make_unique<ConstantBuffer>(sizeof(XMMATRIX) * bonePalette.size(), bonePalette.data());
}

float BattleEnemy::Update_DeltatimeCalc() {
    const auto now = std::chrono::steady_clock::now();
    const float deltaTime = std::clamp(std::chrono::duration<float>(now - _previousUpdate).count(), 0.0f, 1.0f);
    _previousUpdate = now;
    return deltaTime;
}


void BattleEnemy::Update_Skill(float deltaTime) {
    
    XMVECTOR enemyPosVec = XMLoadFloat3(&_position);
    XMVECTOR playerPosVec = XMLoadFloat3(&_targetPlayer->GetPosition());

    XMVECTOR targetDir = XMVector3Normalize(XMVectorSubtract(playerPosVec, enemyPosVec));
    float offset = 100.0f; // 目標位置のオフセット距離
    XMVECTOR newPos = XMVectorSubtract(playerPosVec, XMVectorScale(targetDir, offset));
    XMFLOAT3 out;
    XMStoreFloat3(&out, newPos);
    _position.x = out.x;
    _position.z = out.z;


    auto bonePalette = _animator->Update(deltaTime, _skill->GetClip(), false);
    std::memcpy(
        _bonePaletteBuffer->GetPtr<XMMATRIX>(),
        bonePalette.data(),
        sizeof(XMMATRIX) * bonePalette.size());
    if (_animator->IsFinished(_skill->GetClip()))
    {
		isAttacking = false;
        isAttackFinished = true;
		_animator->Reset();

        if(_targetPlayer->GetStatus().hp <= 0.0f)
        {
			_targetPlayer->SetIsAlive(false);
			if (_targetPlayer->GetIsAlive()) assert(0);

            g_sceneManager->GetBattleScene()->GetTurnManager()->RemoveTurn((void*)_targetPlayer);
			//_targetPlayer->SetNullTargetEnemy();

            if(g_sceneManager->GetBattleScene()->GetIsAlivePlayer())
            {
                _targetPlayer = g_sceneManager->GetBattleScene()->GetAlivePlayer();
            }
            else
            {
                g_sceneManager->GetBattleScene()->SetIsSceneFinished(true);
                g_sceneManager->GetBattleScene()->DidWin(false);
			}
		}
    }
}

void BattleEnemy::Update_StandAnim(float deltaTime) {
    auto bonePalette = _animator->Update(deltaTime, _clipStand, true);
    std::memcpy(
        _bonePaletteBuffer->GetPtr<XMMATRIX>(),
        bonePalette.data(),
        sizeof(XMMATRIX) * bonePalette.size());
}

void BattleEnemy::Update_Gravity(float deltaTime) {
    constexpr float floorHalfSize = 2000.0f;
    const bool aboveFloor = std::abs(_position.x) <= floorHalfSize && std::abs(_position.z) <= floorHalfSize;
    _verticalSpeed -= 9.8f * deltaTime;
    const float nextY = _position.y + _verticalSpeed * deltaTime;
    if (aboveFloor && _position.y >= 0.0f && nextY <= 0.0f) {
        _position.y = 0.0f;
        _verticalSpeed = 0.0f;
    }
    else {
        _position.y = nextY;
    }
}

void BattleEnemy::Draw_Model() {
    for (size_t i = 0; i < _modelData.meshes.size(); ++i) {
        g_app->GetCmdList()->IASetVertexBuffers(0, 1, &_vertexBuffers[i]->GetVertexBufferView());
        g_app->GetCmdList()->IASetIndexBuffer(&_indexBuffers[i]->GetIndexBufferView());

        auto materialHeap = _descriptorHeap->GetDescriptorHeap();
        g_app->GetCmdList()->SetDescriptorHeaps(1, &materialHeap);
        g_app->GetCmdList()->SetGraphicsRootDescriptorTable(4, _descriptorHeap->GetDescriptorHandles()[i]->_gpuHandle);
        g_app->GetCmdList()->DrawIndexedInstanced(_indexBuffers[i]->GetIndexCount(), 1, 0, 0, 0);
    }
}


void BattleEnemy::Update_ActReservation()
{
    if (isAttackFinished)
    {
        _yaw = _homeYaw;
        _position = _homePosition;
        isAttackFinished = false;
        canAct = false;
        g_sceneManager->GetBattleScene()->SetTurnFinished();
        g_sceneManager->GetBattleScene()->SetIsTurning(false);
    }

    if (canAct && g_sceneManager->GetBattleScene()->GetCamera()->GetIsDefault()) {
        canAct = false;
        canDamage = true;
        isAttacking = true;
        _animator->Reset();
    }
} 