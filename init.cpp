#include "game.h"
#include <stdlib.h>

/*
 * 开始界面
 *
 * 原版把封面写死成 F:\作业\3D\...jpg，换台电脑就加载失败。
 * 现在改成从 exe 目录/工程目录里找 cover.jpg；找不到就画一个程序化的靶环，
 * 至少不会因为缺图直接黑屏。
 */

#define BTN_X   40
#define BTN_Y   330
#define BTN_W   240
#define BTN_H   60
#define BTN_GAP 15

static void drawMenuBg(void)
{
	// 深色渐变
	for (int y = 0; y < SCREEN_H; y++)
	{
		int r = 6 + y * 8 / SCREEN_H;
		int g = 10 + y * 20 / SCREEN_H;
		int b = 18 + y * 28 / SCREEN_H;
		setlinecolor(RGB(r, g, b));
		line(0, y, SCREEN_W - 1, y);
	}

	// 左侧一点很淡的网格，和游戏里的地面呼应
	setlinecolor(RGB(12, 30, 38));
	for (int x = 0; x < 320; x += 32)
		line(x, 0, x, SCREEN_H);
	for (int y = 0; y < SCREEN_H; y += 32)
		line(0, y, 320, y);

	// 标题
	setbkmode(TRANSPARENT);
	settextstyle(48, 0, _T("微软雅黑"));
	settextcolor(RGB(0, 235, 220));
	outtextxy(38, 76, _T("3D 狂暴牢八"));

	settextstyle(14, 0, _T("微软雅黑"));
	settextcolor(RGB(105, 150, 160));
	outtextxy(42, 138, _T("MY FIRST C++ / EASYX GAME  ·  2024"));

	setlinecolor(RGB(0, 90, 105));
	line(40, 172, 280, 172);

	settextstyle(14, 0, _T("微软雅黑"));
	settextcolor(RGB(120, 165, 175));
	outtextxy(42, 192, _T("LAST SCORE"));
}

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
	static const TCHAR* label[3] = { _T("NEW GAME"), _T("SETTINGS"), _T("EXIT") };
	COLORREF accent[3] = { RGB(0, 230, 210), RGB(90, 220, 140), RGB(255, 95, 95) };

	settextstyle(24, 0, _T("微软雅黑"));
	for (int i = 0; i < 3; i++)
	{
		int y = BTN_Y + i * (BTN_H + BTN_GAP);
		int on = (hover == i);

		setfillcolor(on ? RGB(18, 52, 60) : RGB(9, 23, 29));
		fillrectangle(BTN_X, y, BTN_X + BTN_W, y + BTN_H);
		setlinecolor(accent[i]);
		rectangle(BTN_X, y, BTN_X + BTN_W, y + BTN_H);

		settextcolor(accent[i]);
		outtextxy(BTN_X + 22, y + 16, label[i]);

		if (on)
		{
			setlinecolor(accent[i]);
			line(BTN_X + BTN_W - 34, y + 30, BTN_X + BTN_W - 18, y + 30);
			line(BTN_X + BTN_W - 24, y + 24, BTN_X + BTN_W - 18, y + 30);
			line(BTN_X + BTN_W - 24, y + 36, BTN_X + BTN_W - 18, y + 30);
		}
	}
}

int init(int lastscore)
{
	TCHAR path[MAX_PATH];
	IMAGE cover, mascot;
	int hasCover = AssetPath(_T("cover.jpg"), path, MAX_PATH);
	if (hasCover)
		loadimage(&cover, path, 660, 614, 1);

	int hasMascot = AssetPath(_T("牢八.png"), path, MAX_PATH);
	if (hasMascot)
		loadimage(&mascot, path, 110, 117, 1);

	mouseShow(1);
	flushmessage(EX_MOUSE);

	drawMenuBg();

	if (hasCover)
		putimage(320, 92, &cover);
	else
		drawFallbackCover();

	if (hasMascot)
		putimage(44, 548, &mascot);

	// 上一局得分
	TCHAR buf[32];
	setbkmode(TRANSPARENT);
	settextstyle(40, 0, _T("微软雅黑"));
	settextcolor(RGB(240, 210, 120));
	swprintf_s(buf, _countof(buf), _T("%d"), lastscore);
	outtextxy(42, 216, buf);

	settextstyle(14, 0, _T("微软雅黑"));
	settextcolor(RGB(95, 135, 145));
	outtextxy(42, 286, _T("A SMALL SHOOTING RANGE, REBUILT."));
	outtextxy(42, 700, _T("v2.0  ·  2024 — 2026"));
	outtextxy(42, 728, _T("WASD 移动  ·  鼠标瞄准  ·  左键射击"));
	outtextxy(42, 752, _T("R 换弹  ·  ESC 返回菜单"));

	drawButtons(-1);

	int lastHover = -2;
	while (true)
	{
		int mx, my;
		mousePos(&mx, &my);

		int hover = -1;
		for (int i = 0; i < 3; i++)
		{
			int y = BTN_Y + i * (BTN_H + BTN_GAP);
			if (mx >= BTN_X && mx <= BTN_X + BTN_W && my >= y && my <= y + BTN_H)
				hover = i;
		}

		if (hover != lastHover)
		{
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
			if (hover == 1) return 2;       // 设置
			if (hover == 2) return 0;       // 退出
		}

		Sleep(16);
	}
}
