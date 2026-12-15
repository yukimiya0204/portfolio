#include "Menu.h"

#include "Application.h"
#include "Botton.h"
#include "Pipeline.h"
#include "BaseTex.h"
#include "common/ResourceTable.h"
#include "common/TransformString.h"

Menu::Menu() {
	//ボタンの色を設定
	startBotton.color = { 0.0f, 0.5f, 1.0f, 1.0f };
	settingBotton.color = { 0.0f, 0.5f, 1.0f, 1.0f };
	exitBotton.color = { 0.0f, 0.5f, 1.0f, 1.0f };
	titleImage.color = { 1.0f, 1.0f, 1.0f, 1.0f };
	//ボタンのホバー状態を初期化
	startBotton.isHovered = false;
	settingBotton.isHovered = false;
	exitBotton.isHovered = false;
	titleImage.isHovered = false;
	//ボタンのクリック状態を初期化
	startBotton.isClicked = false;
	settingBotton.isClicked = false;
	exitBotton.isClicked = false;
	titleImage.isClicked = false;
	
	//ボタンの文字列を設定
	startBotton.path = TransformString::Utf8ToWide(PathMap::GetPath("botton_start.png"));
	settingBotton.path = TransformString::Utf8ToWide(PathMap::GetPath("botton_settings.png"));
	exitBotton.path = TransformString::Utf8ToWide(PathMap::GetPath("botton_exit.png"));
	titleImage.path = TransformString::Utf8ToWide(PathMap::GetPath("title.png"));

	mousePos = { 0.0f, 0.0f };
}

Menu::~Menu() {
}

void Menu::LayoutBottons()
{
	const float windowWidth = static_cast<float>(g_app->GetWindowWidth());
	const float windowHeight = static_cast<float>(g_app->GetWindowHeight());
	//ボタンの高さ・幅を設定
	startBotton.size = { windowWidth / 4.0f, windowHeight / 10.0f };
	settingBotton.size = exitBotton.size = startBotton.size;


	//ボタンの座標を設定
	startBotton.rect.left = (windowWidth - startBotton.size.x) / 2.0f;
	startBotton.rect.top = (windowHeight - startBotton.size.y) / 2.0f;
	startBotton.rect.right = startBotton.rect.left + startBotton.size.x;
	startBotton.rect.bottom = startBotton.rect.top + startBotton.size.y;

	settingBotton.rect.left = (windowWidth - settingBotton.size.x) / 2.0f;
	settingBotton.rect.top = startBotton.rect.bottom + blankSpace;
	settingBotton.rect.right = settingBotton.rect.left + settingBotton.size.x;
	settingBotton.rect.bottom = settingBotton.rect.top + settingBotton.size.y;

	exitBotton.rect.left = (windowWidth - exitBotton.size.x) / 2.0f;
	exitBotton.rect.top = settingBotton.rect.bottom + blankSpace;
	exitBotton.rect.right = exitBotton.rect.left + exitBotton.size.x;
	exitBotton.rect.bottom = exitBotton.rect.top + exitBotton.size.y;

	const float titleW = windowWidth / 2.5f;
	const float titleH = titleW * 0.25f;
	const float gap = windowHeight / 30.0f;

	titleImage.size = { titleW, titleH };
	titleImage.rect.left = (windowWidth - titleW) / 2.0f;
	titleImage.rect.right = titleImage.rect.left + titleW;
	titleImage.rect.bottom = startBotton.rect.top - gap;
	titleImage.rect.top = titleImage.rect.bottom - titleH;
}


//オブジェクト　ボタン　の初期化
void Menu::Init() {
	_startBotton = std::make_unique<Botton>();
	_startBotton->Init(&startBotton);
	_settingBotton = std::make_unique<Botton>();
	_settingBotton->Init(&settingBotton);
	_exitBotton = std::make_unique<Botton>();
	_exitBotton->Init(&exitBotton);
	_titleImage = std::make_unique<Botton>();
	_titleImage->Init(&titleImage);
}


void Menu::Update() {
	LayoutBottons();
	_startBotton->Update();
	_settingBotton->Update();
	_exitBotton->Update();
	_titleImage->Update();	
}


//draw
//描画処理
void Menu::Draw() {
	_startBotton->Draw();
	_settingBotton->Draw();
	_exitBotton->Draw();
	_titleImage->Draw();	
}

void Menu::SetMousePos(XMFLOAT2 mousePos) {
	this->mousePos = mousePos;
	_startBotton->SetMousePos(mousePos);
	_settingBotton->SetMousePos(mousePos);
	_exitBotton->SetMousePos(mousePos);
}