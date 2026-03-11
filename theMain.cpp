#include <DxLib.h>
#include "globals.h"
#include "input.h"
#include "Stage.h"

namespace
{
	const int BGCOLOR[3] = {0, 0, 51}; // 背景色{ 255, 250, 205 }; // 背景色
	int crrTime;
	int prevTime;

	Stage* stage = nullptr;
}


float gDeltaTime = 0.0f;

void DxInit()
{
	ChangeWindowMode(true);
	SetWindowSizeChangeEnableFlag(false, false);
	SetMainWindowText(L"TITLE");
	SetGraphMode(WIN_WIDTH, WIN_HEIGHT, 32);
	SetWindowSizeExtendRate(1.0);
	SetBackgroundColor(BGCOLOR[0],BGCOLOR[1],BGCOLOR[2]);

	
	if (DxLib_Init() == -1)
	{
		DxLib_End();
	}

	SetDrawScreen(DX_SCREEN_BACK);
}

void Initialize()
{
	
	stage = new Stage();
	stage->Initialize();
}

void Update()
{
	stage->Update();
}
void Draw()
{
	
	stage->Draw();
}
void Release()
{

	stage->Release();
}

int WINAPI WinMain(_In_ HINSTANCE hInstance, _In_opt_ HINSTANCE hPrevInstance, _In_ LPSTR lpCmdLine, _In_ int nCmdShow)
{
	DxInit();
	crrTime = GetNowCount();
	prevTime = GetNowCount();

	Initialize(); 
	while (true)
	{
		ClearDrawScreen();
		Input::KeyStateUpdate();

		crrTime = GetNowCount(); 
		float deltaTime = (crrTime - prevTime) / 1000.0f; 
		gDeltaTime = deltaTime; 
		
		
		Update(); 
		Draw(); 

		ScreenFlip();
		WaitTimer(16);

		prevTime = crrTime; 

		if (ProcessMessage() == -1)
			break;
		if (CheckHitKey(KEY_INPUT_ESCAPE) == 1)
			break;
	}

	Release(); 
	DxLib_End();
	return 0;
}
