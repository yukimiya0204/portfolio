#include "WinApplication.h"
#include "Application.h"
#include "Pipeline.h"
#include "Camera.h"

#include "scene/menu/MenuScene.h"
#include "scene/setting/SettingsScene.h"
#include "scene/loading/LoadingScene.h"
#include "scene/gameStart/GameStartScene.h"
#include "scene/battle/BattleScene.h"
#include "scene/gameEnd/GameEndScene.h"


#include "common/ResourceTable.h"

#include "Menu.h"
#include "Botton.h"

#include <windowsx.h>

typedef uint8_t  u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef uint64_t u64;
typedef int8_t   s8;
typedef int16_t  s16;
typedef int32_t  s32;
typedef int64_t  s64;
typedef float    f32; //floating 32
typedef double   f64; //floating 64

BOOL isRequestedFullscreen = false;
BOOL isFullscreen = false;

//メニュー画面
//設定画面
//ロード画面
//ゲーム始まり画面
//戦闘画面
//ゲーム終了画面



WinApplication::WinApplication() {
}

WinApplication::~WinApplication() = default;

WinApplication& WinApplication::GetInstance() {
	static WinApplication instance;
	return instance;
}




LRESULT WindowProc(HWND hwnd, UINT msg, WPARAM wparam, LPARAM lparam) {
	WinApplication& winApp = WinApplication::GetInstance();
	//メニュー画面
	if (winApp._isMenuSceneActive)
	{
		switch (msg) {
			case WM_DESTROY:
			{
				PostQuitMessage(0);
				return 0;
			}
			case WM_SYSKEYDOWN:
			case WM_SYSKEYUP:
			case WM_KEYDOWN:
			case WM_KEYUP:	
			{
				uint32_t VKCode = (uint32_t)wparam;
				bool WasDown = (lparam & (1 << 30)) != 0;
				bool IsDown = (lparam & (1 << 31)) == 0;
				bool AltKeyWasDown = (lparam & (1 << 29)) != 0;
				switch (VKCode) {
					case 'F':
					{
						if (WasDown != 1 && WasDown != IsDown) {
							winApp._isMenuSceneActive = FALSE;
							winApp._isGameStartSceneActive = TRUE;
						}
					}
				}
			}
			case WM_MOUSEMOVE:
			{
				float x = static_cast<float>(GET_X_LPARAM(lparam));   
				float y = static_cast<float>(GET_Y_LPARAM(lparam));
				winApp.GetMenuScene().SetMousePos(XMFLOAT2{ x, y });
				break;
			}
			case WM_LBUTTONDOWN:
			{
				if(winApp.GetMenuScene().GetMenu().GetStartBotton().IsHovered())
				{
					winApp._isMenuSceneActive = FALSE;
					winApp._isGameStartSceneActive = TRUE;
				}
				else if(winApp.GetMenuScene().GetMenu().GetSettingBotton().IsHovered())
				{
					winApp._isMenuSceneActive = FALSE;
					winApp._isSettingsSceneActive = TRUE;
				}
				else if (winApp.GetMenuScene().GetMenu().GetExitBotton().IsHovered())
				{
					PostQuitMessage(0);
					return 0;
				}
				break;
			}
		}
	} 
	else if(winApp._isGameStartSceneActive) {
		switch (msg) {
		case WM_DESTROY:
		{
			PostQuitMessage(0);
			return 0;
		}
		case WM_SYSKEYDOWN:
		case WM_SYSKEYUP:
		case WM_KEYDOWN:
		case WM_KEYUP:
		{
			uint32_t VKCode = (uint32_t)wparam;
			bool WasDown = (lparam & (1 << 30)) != 0;
			bool IsDown = (lparam & (1 << 31)) == 0;
			bool AltKeyWasDown = (lparam & (1 << 29)) != 0;
			switch (VKCode) {
			case VK_UP:
			{}
			case VK_DOWN:
			{}
			case VK_LEFT:
			{}
			case VK_RIGHT:
			{}
			case 'F':
			{
				if (WasDown != 1 && WasDown != IsDown) {
					isRequestedFullscreen = true;
				}
			}
			}
			break;
		}

		case WM_INPUT:
		{
			UINT dwSize = 0;
			GetRawInputData((HRAWINPUT)lparam, RID_INPUT, nullptr, &dwSize,
				sizeof(RAWINPUTHEADER));
			if (dwSize == 0) break;

			std::vector<BYTE> buffer(dwSize);

			if (GetRawInputData((HRAWINPUT)lparam, RID_INPUT, buffer.data(), &dwSize,
				sizeof(RAWINPUTHEADER)) != dwSize) {
				break;                                    //失敗
			}

			const RAWINPUT* input = reinterpret_cast<const RAWINPUT*>(buffer.data());
			if (input->header.dwType == RIM_TYPEMOUSE &&
				!(input->data.mouse.usFlags & MOUSE_MOVE_ABSOLUTE))
			{
				auto* camera = winApp.GetGameStartScene().GetCamera();
				if (camera) {
					camera->AddMouseDelta(
						static_cast<float>(input->data.mouse.lLastX),
						static_cast<float>(input->data.mouse.lLastY));
				
				}
			}
			break;   
		}

		}
	}
	
	return DefWindowProc(hwnd, msg, wparam, lparam);
}

void WinApplication::CreateGameWindow(HWND& hwnd, WNDCLASSEX& windowClass) {
	HINSTANCE hInstance = GetModuleHandle(nullptr);

	// ウィンドウクラスの設定
	windowClass.cbSize = sizeof(WNDCLASSEX);
	windowClass.lpfnWndProc = (WNDPROC)WindowProc;
	windowClass.lpszClassName = _T("GameWindowClass");
	windowClass.hInstance = GetModuleHandle(0);
	RegisterClassEx(&windowClass);

   RECT wrc = { 0, 0, _screen.width, _screen.height };
	AdjustWindowRect(&wrc, WS_OVERLAPPEDWINDOW, false);

	// ウィンドウの作成
	hwnd = CreateWindow(
		windowClass.lpszClassName,
		_windowTitle.c_str(),
		WS_OVERLAPPEDWINDOW,
		CW_USEDEFAULT, CW_USEDEFAULT,
		wrc.right - wrc.left, wrc.bottom - wrc.top,
		nullptr, nullptr, hInstance, nullptr
	);

}

void WinApplication::InitMouse(HWND& hwnd) {
	RAWINPUTDEVICE rid;
	rid.usUsagePage = 0x01; 
	rid.usUsage = 0x02;     
	rid.dwFlags = 0;       
	rid.hwndTarget = hwnd; 
	if (RegisterRawInputDevices(&rid, 1, sizeof(rid)) == FALSE) {
		GetLastError();
	}
}

bool WinApplication::Init() {
	// ウィンドウの初期化
	CreateGameWindow(_hwnd, _windowClass);
	InitMouse(_hwnd);

	_app = new Application(_hwnd, _screen, _windowTitle);
    g_app = _app;
	if (!g_app->Init()) return false;

	PathMap::Init("elekibear", { "assets" });
	FileMap::Init();

	_menuScene = std::make_unique<MenuScene>();
	_settingsScene = std::make_unique<SettingsScene>();
	_loadingScene = std::make_unique<LoadingScene>();
	_gameStartScene = std::make_unique<GameStartScene>();
	_battleScene = std::make_unique<BattleScene>();
	_gameEndScene = std::make_unique<GameEndScene>();

	return true;
}

void WinApplication::Update() {
	
}

void WinApplication::Run() {
	ShowWindow(_hwnd, SW_SHOW);
	MSG msg{};
	while (true) {
		while (PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE)) {
			if (msg.message == WM_QUIT) {
              return;
			}
           TranslateMessage(&msg);
			DispatchMessage(&msg);
		}

		if(isRequestedFullscreen) {
			isRequestedFullscreen = false;
			auto swapChain = _app->GetSwapChain();
			swapChain->GetFullscreenState(&isFullscreen, nullptr);
			swapChain->SetFullscreenState(!isFullscreen, nullptr);
			_app->ResizeBackBuffer();
		}

		if(_isMenuSceneActive) {
			_menuScene->Update();
			_menuScene->Draw();
		} else if(_isSettingsSceneActive) {
			_settingsScene->Update();
			_settingsScene->Draw();
		} else if(_isLoadingSceneActive) {
			_loadingScene->Update();
			_loadingScene->Draw();
		} else if(_isGameStartSceneActive) {
			_gameStartScene->Update();
			_gameStartScene->Draw();
		} else if(_isBattleSceneActive) {
			_battleScene->Update();
			_battleScene->Draw();
		} else if(_isGameEndSceneActive) {
			_gameEndScene->Update();
			_gameEndScene->Draw();
		}
		

	}
}

void WinApplication::Terminate() {
	DestroyWindow(_hwnd);
	UnregisterClass(_windowClass.lpszClassName, _windowClass.hInstance);
}

