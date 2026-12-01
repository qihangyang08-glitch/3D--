#include "game.h"
#include <stdlib.h>

/*
 * 设置界面
 *
 * 原版的三条滑条点击区域互相重叠，而且没有“当前值”的反馈。
 * 这里保留标尺 + 角色头像的样式，但把每一行拆成独立区域，点哪一格就是哪一格。
 */

#define TRACK_X1 320
#define TRACK_X2 820
#define TRACK_STEP 125
#define BACK_X1 760
#define BACK_Y1 718
#define BACK_X2 930
#define BACK_Y2 766

static const int   speedVal[5] = { 7, 8, 9, 10, 11 };
static const float sensVal[5] = { 4.0f, 3.0f, 2.0f, 1.5f, 1.0f };
static const float dmgVal[5] = { 0.25f, 0.5f, 1.0f, 1.5f, 2.0f };
static const int   rowY[3] = { 240, 430, 620 };
static const TCHAR* rowName[3] = { _T("SPEED"), _T("SENSITIVITY"), _T("DAMAGE") };
static const TCHAR* tickText[3][5] =
{
	{ _T("7"), _T("8"), _T("9"), _T("10"), _T("11") },
	{ _T("4"), _T("3"), _T("2"), _T("1.5"), _T("1") },
	{ _T("0.25x"), _T("0.5x"), _T("1x"), _T("1.5x"), _T("2x") }
};

static int currentIndex(int row)
{
	int best = 0;

	if (row == 0)
	{
		int bestd = 1000000;
		for (int i = 0; i < 5; i++)
		{
			int d = abs(speedVal[i] - sv);
			if (d < bestd)
			{
				bestd = d;
				best = i;
			}
		}
		return best;
	}

	double v = (row == 1) ? (double)sw : (double)demagex;
	const float* table = (row == 1) ? sensVal : dmgVal;
	double bestd = 1e9;
	for (int i = 0; i < 5; i++)
	{
		double d = fabs((double)table[i] - v);
		if (d < bestd)
		{
			bestd = d;
			best = i;
		}
	}
	return best;
}

static void drawSettings(int hoverBack, IMAGE thumb[3], int hasThumb[3])
{
	// 背景
	for (int y = 0; y < SCREEN_H; y++)
	{
		int r = 7 + y * 8 / SCREEN_H;
		int g = 12 + y * 18 / SCREEN_H;
		int b = 22 + y * 24 / SCREEN_H;
		setlinecolor(RGB(r, g, b));
		line(0, y, SCREEN_W - 1, y);
	}
	setlinecolor(RGB(12, 30, 38));
	for (int x = 0; x < SCREEN_W; x += 40)
		line(x, 0, x, SCREEN_H);

	setbkmode(TRANSPARENT);
	settextstyle(42, 0, _T("微软雅黑"));
	settextcolor(RGB(0, 235, 220));
	outtextxy(60, 36, _T("SETTINGS"));

	settextstyle(14, 0, _T("微软雅黑"));
	settextcolor(RGB(100, 145, 155));
	outtextxy(62, 88, _T("点击刻度调整，设置立即生效 / CLICK A TICK TO APPLY"));

	for (int row = 0; row < 3; row++)
	{
		int y = rowY[row];
		int idx = currentIndex(row);

		settextstyle(24, 0, _T("微软雅黑"));
		settextcolor(RGB(210, 240, 240));
		outtextxy(62, y - 18, rowName[row]);

		TCHAR vbuf[32];
		if (row == 0)
			swprintf_s(vbuf, _countof(vbuf), _T("%d"), sv);
		else if (row == 1)
			swprintf_s(vbuf, _countof(vbuf), _T("%.2g"), sw);
		else
			swprintf_s(vbuf, _countof(vbuf), _T("%.2gx"), demagex);

		settextstyle(18, 0, _T("微软雅黑"));
		settextcolor(RGB(240, 210, 120));
		outtextxy(62, y + 18, vbuf);

		// 轨道
		setlinecolor(RGB(48, 78, 88));
		line(TRACK_X1, y, TRACK_X2, y);

		for (int i = 0; i < 5; i++)
		{
			int tx = TRACK_X1 + i * TRACK_STEP;
			setlinecolor(i == idx ? RGB(0, 220, 190) : RGB(60, 96, 106));
			line(tx, y - 10, tx, y + 10);

			settextstyle(14, 0, _T("微软雅黑"));
			settextcolor(i == idx ? RGB(0, 230, 200) : RGB(95, 135, 145));
			outtextxy(tx - 8, y + 18, tickText[row][i]);
		}

		// 已选中的一段 + 滑块
		int px = TRACK_X1 + idx * TRACK_STEP;
		setlinecolor(RGB(0, 210, 180));
		line(TRACK_X1, y, px, y);
		setfillcolor(RGB(0, 235, 200));
		fillcircle(px, y, 8);
		setfillcolor(RGB(8, 20, 26));
		fillcircle(px, y, 4);

		// 角色头像
		if (hasThumb[row])
		{
			putimage(px - 40, y - 120, &thumb[row]);
		}
		else
		{
			setfillcolor(RGB(20, 45, 55));
			fillcircle(px, y - 80, 34);
			settextstyle(14, 0, _T("微软雅黑"));
			settextcolor(RGB(100, 145, 155));
			outtextxy(px - 20, y - 88, _T("NO IMG"));
		}
	}

	// 返回按钮
	setfillcolor(hoverBack ? RGB(30, 78, 70) : RGB(12, 32, 38));
	fillrectangle(BACK_X1, BACK_Y1, BACK_X2, BACK_Y2);
	setlinecolor(hoverBack ? RGB(120, 255, 220) : RGB(0, 150, 150));
	rectangle(BACK_X1, BACK_Y1, BACK_X2, BACK_Y2);
	settextstyle(22, 0, _T("微软雅黑"));
	settextcolor(hoverBack ? RGB(150, 255, 230) : RGB(0, 220, 200));
	outtextxy(BACK_X1 + 30, BACK_Y1 + 12, _T("BACK"));

	settextstyle(13, 0, _T("微软雅黑"));
	settextcolor(RGB(80, 115, 125));
	outtextxy(60, 700, _T("SPEED 速度  ·  SENSITIVITY 灵敏度  ·  DAMAGE 伤害"));
}

int set(void)
{
	IMAGE thumb[3];
	int hasThumb[3] = { 0, 0, 0 };

	TCHAR path[MAX_PATH];
	if (AssetPath(_T("YANAMI.jpg"), path, MAX_PATH))
	{
		loadimage(&thumb[0], path, 80, 80, 1);
		hasThumb[0] = 1;
	}
	if (AssetPath(_T("YAKISHIO.jpg"), path, MAX_PATH))
	{
		loadimage(&thumb[1], path, 80, 80, 1);
		hasThumb[1] = 1;
	}
	if (AssetPath(_T("KOMARI.jpg"), path, MAX_PATH))
	{
		loadimage(&thumb[2], path, 80, 80, 1);
		hasThumb[2] = 1;
	}

	mouseShow(1);
	flushmessage(EX_MOUSE);

	drawSettings(0, thumb, hasThumb);
	int lastHover = 0;

	while (true)
	{
		int mx, my;
		mousePos(&mx, &my);

		int hover = (mx >= BACK_X1 && mx <= BACK_X2 && my >= BACK_Y1 && my <= BACK_Y2);
		if (hover != lastHover)
		{
			drawSettings(hover, thumb, hasThumb);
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
			if (hover)
				return 0;

			for (int row = 0; row < 3; row++)
			{
				int y = rowY[row];
				if (my >= y - 60 && my <= y + 70 && mx >= TRACK_X1 && mx <= TRACK_X2)
				{
					int idx = (mx - TRACK_X1) * 5 / (TRACK_X2 - TRACK_X1);
					if (idx < 0) idx = 0;
					if (idx > 4) idx = 4;

					if (row == 0) sv = speedVal[idx];
					else if (row == 1) sw = sensVal[idx];
					else demagex = dmgVal[idx];

					drawSettings(hover, thumb, hasThumb);
					break;
				}
			}
		}

		Sleep(16);
	}
}
