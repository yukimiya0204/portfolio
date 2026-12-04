#include "WinApplication.h"

#include <Windows.h>

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
	auto& winApp = WinApplication::GetInstance();
	if (winApp.Init() == false)
	{
		return -1;
	}
	winApp.Run();
	winApp.Terminate();
	return 0;
}