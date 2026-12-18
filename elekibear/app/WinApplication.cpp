#include "WinApplication.h"
#include "Application.h"
#include "Pipeline.h"
#include "Camera.h"
#include "Player.h"

#include "SceneManager.h"
#include "scene/menu/MenuScene.h"
#include "scene/loading/LoadingScene.h"
#include "scene/gameStart/GameStartScene.h"
#include "scene/battle/BattleScene.h"
#include "scene/gameEnd/GameEndScene.h"

#include "CollisionManager.h"

#include "common/ResourceTable.h"

#include "Menu.h"
#include "GameEnd.h"
#include "Botton.h"

#include <windowsx.h>



BOOL isRequestedFullscreen = false;
BOOL isFullscreen = false;
BOOL isRequestedResize = false;
BOOL resize = false;

WinApplication::WinApplication() {
}

WinApplication::~WinApplication() = default;

WinApplication& WinApplication::GetInstance() {
	static WinApplication instance;
	return instance;
}

LRESULT WindowProc(HWND hwnd, UINT msg, WPARAM wparam, LPARAM lparam) {
	WinApplication& winApp = WinApplication::GetInstance();
	SceneManager* sceneManager = winApp.GetSceneManager();
	if (!sceneManager) {
		return DefWindowProc(hwnd, msg, wparam, lparam);
	}
	if (msg == WM_SIZE) {
		if (wparam != SIZE_MINIMIZED) {     // 最小化は、幅と高さが 0 になるので、無視
			isRequestedResize = true;
		}
		return 0;
	}

	if (sceneManager->IsMenuSceneActive())
	{
		switch (msg) {
			case WM_DESTROY:
			{
				g_sceneManager->Terminate();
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
				switch (VKCode) {
					case 'F':
					{
						if (WasDown != 1 && WasDown != IsDown) {
							isRequestedFullscreen = true;
						}
						break;
					}
				}
				break;
			}
			case WM_MOUSEMOVE:
			{
				float x = static_cast<float>(GET_X_LPARAM(lparam));
				float y = static_cast<float>(GET_Y_LPARAM(lparam));
				sceneManager->GetMenuScene()->SetMousePos(XMFLOAT2{ x, y });
				break;
			}
			case WM_LBUTTONDOWN:
			{
				if(sceneManager->GetMenuScene()->GetMenu().GetStartBotton().IsHovered())
				{
					sceneManager->GetLoadingScene()->GameInit();
					sceneManager->MoveToLoadingScene();
				}
				else if (sceneManager->GetMenuScene()->GetMenu().GetExitBotton().IsHovered())
				{
					PostQuitMessage(0);
					return 0;
				}
				break;
			}
		}
	}
	else if (sceneManager->IsLoadingSceneActive()) {
		switch (msg) {
			case WM_DESTROY:
			{
				g_sceneManager->Terminate();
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
				switch (VKCode) {
				case 'F':
				{
					if (WasDown != 1 && WasDown != IsDown) {
						isRequestedFullscreen = true;
					}
					break;
				}
				}
				break;
			}
		}
	}
	else if(sceneManager->IsGameStartSceneActive()) {
		switch (msg) {
			case WM_DESTROY:
			{
				g_sceneManager->Terminate();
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
				switch (VKCode) {
					case 'F':
					{
						if (WasDown != 1 && WasDown != IsDown) {
						 isRequestedFullscreen = true;
						}
						break;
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
					break;
				}

				const RAWINPUT* input = reinterpret_cast<const RAWINPUT*>(buffer.data());
				if (input->header.dwType == RIM_TYPEMOUSE &&
					!(input->data.mouse.usFlags & MOUSE_MOVE_ABSOLUTE))
				{
					auto* camera = sceneManager->GetGameStartScene()->GetCamera();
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
	else if(sceneManager->IsBattleSceneActive()) {
		switch (msg) {
			case WM_DESTROY:
			{
				g_sceneManager->Terminate();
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
				switch (VKCode) {
					case VK_UP:
					case VK_DOWN:
					case VK_LEFT:
					case VK_RIGHT:
						break;
					case 'F':
					{
						if (WasDown != 1 && WasDown != IsDown) {
						 isRequestedFullscreen = true;
						}
						break;
					}
				}
				break;
			}
		}
	}else if (sceneManager->IsGameEndSceneActive())
	{
		switch (msg) {
			case WM_DESTROY:
			{
				g_sceneManager->Terminate();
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
				switch (VKCode) {
				case 'F':
				{
					if (WasDown != 1 && WasDown != IsDown) {
						isRequestedFullscreen = true;
					}
					break;
				}
				}
				break;
			}
			case WM_MOUSEMOVE:
			{
				float x = static_cast<float>(GET_X_LPARAM(lparam));
				float y = static_cast<float>(GET_Y_LPARAM(lparam));
				sceneManager->GetGameEndScene()->SetMousePos(XMFLOAT2{ x, y });
				break;
			}
			case WM_LBUTTONDOWN:
			{
				if (sceneManager->GetGameEndScene()->GetGameEnd().GetRetryBotton().IsHovered())
				{
					g_sceneManager->ResetScenes();
					g_sceneManager->MoveToMenuScene();

				}
				else if (sceneManager->GetGameEndScene()->GetGameEnd().GetExitBotton().IsHovered())
				{
					g_sceneManager->Terminate();
					PostQuitMessage(0);
					return 0;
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

	_collisionManager = new CollisionManager();
	g_collisionManager = _collisionManager;

	_app = new Application(_hwnd, _screen, _windowTitle);
    g_app = _app;
	if (!g_app->Init()) return false;

	PathMap::Init("elekibear", { "assets" });
	FileMap::Init();

	_sceneManager = new SceneManager();
	g_sceneManager = _sceneManager;
	_sceneManager->Init();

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

		resize = false;

		if(isRequestedFullscreen) {
			isRequestedFullscreen = false;
			g_app->WaitGPU();
			auto swapChain = _app->GetSwapChain();
			swapChain->GetFullscreenState(&isFullscreen, nullptr);
			swapChain->SetFullscreenState(!isFullscreen, nullptr);
			isRequestedResize = true;
			resize = true;
		}

		if(isRequestedResize) {
			isRequestedResize = false;
			if(!_app->ResizeBackBuffer(resize)) assert(0);
		}

		if (_sceneManager->IsMenuSceneActive()) {
			_sceneManager->GetMenuScene()->Update();
			_sceneManager->GetMenuScene()->Draw();
		}else if (_sceneManager->IsLoadingSceneActive()) {
			_sceneManager->GetLoadingScene()->Update();
			_sceneManager->GetLoadingScene()->Draw();
		}
		else if (_sceneManager->IsGameStartSceneActive()) {
			_sceneManager->GetGameStartScene()->Update();

			if (_sceneManager->GetGameStartScene()->GetPlayer()->GetIsAttackFinished() &&
				_sceneManager->GetGameStartScene()->GetPlayer()->GetTargetEnemy() != nullptr)
			{
				_sceneManager->GetLoadingScene()->BattleInit();
				_sceneManager->MoveToLoadingScene();
				continue;
			}

			_sceneManager->GetGameStartScene()->Draw();
		}
		else if (_sceneManager->IsBattleSceneActive()) {
			_sceneManager->GetBattleScene()->Update();
		
			if(_sceneManager->GetBattleScene()->GetIsSceneFinished()) {
				bool isClear = _sceneManager->GetBattleScene()->GetDidWin();
				_sceneManager->MoveToGameEndScene();
				_sceneManager->GetGameEndScene()->GameEndInit(isClear);
				continue;
			}
			_sceneManager->GetBattleScene()->Draw();
		}
		else if (_sceneManager->IsGameEndSceneActive()) {
			_sceneManager->GetGameEndScene()->Update();
			_sceneManager->GetGameEndScene()->Draw();
		}

		if(g_app->GetIsScreenResized()) {
			g_app->InitIsScreenResized();
		}
	}
}

void WinApplication::Terminate() {
	DestroyWindow(_hwnd);
	UnregisterClass(_windowClass.lpszClassName, _windowClass.hInstance);
}

