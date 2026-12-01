#include <windows.h>

// MinGW 下用 -mwindows 时由 WinMainCRTStartup 进入；真正的逻辑仍在 main.cpp 的 main()。
int main(void);

int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int)
{
	return main();
}
