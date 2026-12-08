#include "Menu.h"

#include "Application.h"
#include "Botton.h"
#include "Pipeline.h"
#include "BaseTex.h"
#include "common/ResourceTable.h"
#include "common/TransformString.h"

Menu::Menu() {
	const float windowWidth = static_cast<float>(g_app->GetWindowWidth());
	const float windowHeight = static_cast<float>(g_app->GetWindowHeight());
	//ボタンの高さ・幅を設定
	startBotton.size = { 200, 50 };
	settingBotton.size = { 200, 50 };
	exitBotton.size = { 200, 50 };

	//ボタンの座標を設定
 startBotton.rect.left = (windowWidth - startBotton.size.x) / 2;
	startBotton.rect.top = (windowHeight - startBotton.size.y) / 2;
	startBotton.rect.right = startBotton.rect.left + startBotton.size.x;
	startBotton.rect.bottom = startBotton.rect.top + startBotton.size.y;

 settingBotton.rect.left = (windowWidth - settingBotton.size.x) / 2;
	settingBotton.rect.top = startBotton.rect.bottom + blankSpace;
	settingBotton.rect.right = settingBotton.rect.left + settingBotton.size.x;
	settingBotton.rect.bottom = settingBotton.rect.top + settingBotton.size.y;

   exitBotton.rect.left = (windowWidth - exitBotton.size.x) / 2;
	exitBotton.rect.top = settingBotton.rect.bottom + blankSpace;
	exitBotton.rect.right = exitBotton.rect.left + exitBotton.size.x;
	exitBotton.rect.bottom = exitBotton.rect.top + exitBotton.size.y;

	//ボタンの色を設定
	startBotton.color = { 0.0f, 0.5f, 1.0f, 1.0f };
	settingBotton.color = { 0.0f, 0.5f, 1.0f, 1.0f };
	exitBotton.color = { 0.0f, 0.5f, 1.0f, 1.0f };
	//ボタンのホバー状態を初期化
	startBotton.isHovered = false;
	settingBotton.isHovered = false;
	exitBotton.isHovered = false;
	//ボタンのクリック状態を初期化
	startBotton.isClicked = false;
	settingBotton.isClicked = false;
	exitBotton.isClicked = false;
	//ボタンの文字列を設定
 startBotton.path = TransformString::Utf8ToWide(PathMap::GetPath("button_start.png"));
	settingBotton.path = TransformString::Utf8ToWide(PathMap::GetPath("button_settings.png"));
	exitBotton.path = TransformString::Utf8ToWide(PathMap::GetPath("button_exit.png"));

	mousePos = { 0.0f, 0.0f };

	Init();
}

Menu::~Menu() {
}


//ボタンは三つ スタート　設定　終了

//マウスのカーソルの座標によって変化

//スタート * 3
//ボタンの座標　幅　高さ　色　文字列
// ボタンを光らせる
// スタートボタン内にいるかどうか bool
// スタートボタンを光らせる関数
// スタートボタンが押されたかどうか bool


//init 
//オブジェクト　ボタン　の初期化
void Menu::Init() {
	_startBotton = std::make_unique<Botton>(startBotton);
	_settingBotton = std::make_unique<Botton>(settingBotton);
	_exitBotton = std::make_unique<Botton>(exitBotton);
}

//update 
//ボタンの色変化
void Menu::Update() {
	_startBotton->Update();
	_settingBotton->Update();
	_exitBotton->Update();
}


//draw
//描画処理
void Menu::Draw() {

	_startBotton->Draw();
	_settingBotton->Draw();
	_exitBotton->Draw();
}

//terminate

void Menu::SetMousePos(XMFLOAT2 mousePos) {
	this->mousePos = mousePos;
	_startBotton->SetMousePos(mousePos);
	_settingBotton->SetMousePos(mousePos);
	_exitBotton->SetMousePos(mousePos);
}