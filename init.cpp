#include "game.h"
#include "records.h"
#include <stdlib.h>

/*
 * 开始界面
 *
 * 恢复原版的白底、简单色块按钮和大封面：
 *   - 左侧 200px 窄栏：标题、历史记录 Top 5、限时规则；
 *   - 右侧 800x800：原版封面；
 *   - 三个按钮的位置和颜色沿用原版（NEW GAME / EXIT / SETTINGS）。
 * 首页不再只显示“上一局”，而是显示保存在本地的历史最高分前 5 局。
 */

static void drawFallbackCover(void)
{
	int cx = 650, cy = 400;

	setfillcolor(RGB(235, 235, 230));
	fillcircle(cx, cy, 270);
	setfillcolor(RGB(220, 45, 45));
	fillcircle(cx, cy, 230);
	setfillcolor(RGB(235, 235, 230));
	fillcircle(cx, cy, 180);
	setfillcolor(RGB(220, 45, 45));
	fillcircle(cx, cy, 120);
	setfillcolor(RGB(235, 235, 230));
	fillcircle(cx, cy, 70);
	setfillcolor(RGB(220, 45, 45));
	fillcircle(cx, cy, 24);

	settextstyle(22, 0, _T("微软雅黑"));
	settextcolor(RGB(90, 110, 120));
	outtextxy(cx - 40, cy + 300, _T("TARGET"));
}

static void drawButtons(int hover)
{
	// 原版的三个色块：青、蓝、灰
	setfillcolor(CYAN);
	fillrectangle(0, 200, 200, 300);

	setfillcolor(BLUE);
	fillrectangle(0, 400, 200, 500);

	setfillcolor(RGB(190, 190, 190));
	fillrectangle(0, 600, 200, 700);

	setbkmode(TRANSPARENT);
	settextstyle(24, 0, _T("微软雅黑"));

	settextcolor(BLACK);
	outtextxy(45, 240, _T("NEW GAME"));

	settextcolor(WHITE);
	outtextxy(78, 440, _T("EXIT"));

	settextcolor(RGB(0, 100, 0));
	outtextxy(48, 640, _T("SETTINGS"));

	// 悬停：只加一个黑色边框，保持原版的简单感
	if (hover >= 0 && hover <= 2)
	{
		int y = 200 + hover * 200;
		setlinecolor(BLACK);
		rectangle(1, y + 1, 199, y + 99);
	}
}

int init(void)
{
	TCHAR path[MAX_PATH];
	IMAGE cover;
	int hasCover = AssetPath(_T("cover.jpg"), path, MAX_PATH);
	if (hasCover)
		loadimage(&cover, path, 800, 800, 1);

	mouseShow(1);
	flushmessage(EX_MOUSE);

	setbkcolor(WHITE);
	cleardevice();

	// 左侧：标题 + 历史记录
	setbkmode(TRANSPARENT);
	settextstyle(18, 0, _T("微软雅黑"));
	settextcolor(BLACK);
	outtextxy(8, 8, _T("3D 狂暴牢八"));

	settextstyle(14, 0, _T("微软雅黑"));
	settextcolor(RGB(80, 90, 95));
	outtextxy(10, 36, _T("历史记录 / TOP 5"));

	ScoreRecord rec[5];
	int n = LoadRecords(rec, 5);

	if (n == 0)
	{
		settextstyle(12, 0, _T("微软雅黑"));
		settextcolor(RGB(130, 140, 145));
		outtextxy(10, 62, _T("暂无记录"));
		outtextxy(10, 84, _T("完成一局后自动保存"));
	}
	else
	{
		for (int i = 0; i < n; i++)
		{
			int y = 58 + i * 19;

			TCHAR line[64];
			settextstyle(12, 0, _T("微软雅黑"));
			settextcolor(i == 0 ? RGB(200, 80, 0) : RGB(45, 55, 60));
			swprintf_s(line, _countof(line), _T("%d.  %d"), i + 1, rec[i].score);
			outtextxy(10, y, line);

			swprintf_s(line, _countof(line), _T("%02d-%02d"), rec[i].month, rec[i].day);
			settextcolor(RGB(120, 130, 135));
			outtextxy(145, y, line);
		}
	}

	settextstyle(12, 0, _T("微软雅黑"));
	settextcolor(RGB(100, 110, 115));
	outtextxy(10, 160, _T("100 秒限时 · 击靶计分"));
	settextstyle(10, 0, _T("微软雅黑"));
	outtextxy(10, 180, _T("v1.2 · 2024 — 2026"));

	// 右侧封面（原版就是 200,0 起、800x800）
	if (hasCover)
		putimage(200, 0, &cover);
	else
		drawFallbackCover();

	setlinecolor(RGB(220, 220, 220));
	line(199, 0, 199, 800);

	drawButtons(-1);

	int lastHover = -2;
	while (true)
	{
		int mx, my;
		mousePos(&mx, &my);

		int hover = -1;
		if (mx >= 0 && mx <= 200)
		{
			if (my >= 200 && my <= 300)      hover = 0;   // NEW GAME
			else if (my >= 400 && my <= 500) hover = 1;   // EXIT
			else if (my >= 600 && my <= 700) hover = 2;   // SETTINGS
		}

		if (hover != lastHover)
		{
			// 重绘左栏按钮区，避免旧边框残留
			drawButtons(hover);
			lastHover = hover;
		}

		int click = 0;
		ExMessage m;
		while (peekmessage(&m, EX_MOUSE))
		{
			if (m.message == WM_LBUTTONDOWN)
				click = 1;
		}

		if (click)
		{
			if (hover == 0) return 1;       // 新游戏
			if (hover == 1) return 0;       // 退出
			if (hover == 2) return 2;       // 设置
		}

		Sleep(16);
	}
}
