#include "GameEnd.h"

#include "Application.h"
#include "SceneManager.h"
#include "Pipeline.h"
#include "Botton.h"
#include "common/ResourceTable.h"
#include "common/TransformString.h"

GameEnd::GameEnd() {
    LayoutButtons();   // 以前のレイアウト計算をここに移す

    _retryInfo.color = { 0.0f, 0.5f, 1.0f, 1.0f };
    _exitInfo.color = { 0.0f, 0.5f, 1.0f, 1.0f };
    _retryInfo.isHovered = _exitInfo.isHovered = false;
    _retryInfo.isClicked = _exitInfo.isClicked = false;

    _retryInfo.path = TransformString::Utf8ToWide(PathMap::GetPath("botton_retry.png"));
    _exitInfo.path = TransformString::Utf8ToWide(PathMap::GetPath("botton_exit.png"));

    mousePos = { 0.0f, 0.0f };
}

GameEnd::~GameEnd(){
}

void GameEnd::LayoutButtons() {
    const float w = static_cast<float>(g_app->GetWindowWidth());
    const float h = static_cast<float>(g_app->GetWindowHeight());

    _retryInfo.size = { w / 4.0f, h / 10.0f };
    _exitInfo.size = _retryInfo.size;

    const float offsetY = h / 8.0f;   // ボタンを下げる量
    const float totalH = _retryInfo.size.y * 2.0f + _blankSpace;
    const float top = (h - totalH) / 2.0f + offsetY;
    const float left = (w - _retryInfo.size.x) / 2.0f;

    _retryInfo.rect.left = left;
    _retryInfo.rect.top = top;
    _retryInfo.rect.right = left + _retryInfo.size.x;
    _retryInfo.rect.bottom = top + _retryInfo.size.y;

    _exitInfo.rect.left = left;
    _exitInfo.rect.top = _retryInfo.rect.bottom + _blankSpace;
    _exitInfo.rect.right = left + _exitInfo.size.x;
    _exitInfo.rect.bottom = _exitInfo.rect.top + _exitInfo.size.y;

    const float titleW = w / 2.5f;
    const float titleH = titleW * 0.25f;   
    const float gap = h / 30.0f;

    _titleInfo.size = { titleW, titleH };
    _titleInfo.rect.left = (w - titleW) / 2.0f;
    _titleInfo.rect.right = _titleInfo.rect.left + titleW;
    _titleInfo.rect.bottom = _retryInfo.rect.top - gap;
    _titleInfo.rect.top = _titleInfo.rect.bottom - titleH;
}

void GameEnd::Init(bool isClear) {
    _titleInfo.path = TransformString::Utf8ToWide(
        PathMap::GetPath(isClear ? "clear.png" : "gameover.png"));
    _titleInfo.color = { 1.0f, 1.0f, 1.0f, 1.0f };
    _titleInfo.isHovered = _titleInfo.isClicked = false;

	_titleImage = std::make_unique<Botton>();
	_titleImage->Init(&_titleInfo);
    _retryBotton = std::make_unique<Botton>();
    _retryBotton->Init(&_retryInfo);
    _exitBotton = std::make_unique<Botton>();
    _exitBotton->Init(&_exitInfo);
}

void GameEnd::Update() {
    LayoutButtons();
    _titleImage->Update();
    _retryBotton->Update();
    _exitBotton->Update();
}

void GameEnd::Draw() {
	_titleImage->Draw();
    _retryBotton->Draw();
    _exitBotton->Draw();
}

void GameEnd::SetMousePos(XMFLOAT2 mousePos) {
    this->mousePos = mousePos;

    _retryBotton->SetMousePos(mousePos);
    _exitBotton->SetMousePos(mousePos);
}