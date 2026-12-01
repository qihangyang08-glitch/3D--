#include "game.h"
#include <stdlib.h>

/*
 * HUD 与右下角...不，右上角的小地图
 *
 * 小地图之所以在原版里“误差大”，根子不在绘制，而在世界坐标本身被每帧
 * 整数旋转/平移污染了。现在地图块和玩家都用绝对世界坐标，小地图只是
 * 做一次线性缩放，所以它和主视角永远对得上。
 */

#define MM_X 778
#define MM_Y 24
#define MM_W 198
#define MM_H 186

static int g_mouseShown = 1;

void mouseShow(int show)
{
	show = show ? 1 : 0;
	if (g_mouseShown == show)
		return;
	g_mouseShown = show;
	ShowCursor(show ? TRUE : FALSE);
}

void mousePos(int* x, int* y)
{
	POINT p;
	if (!GetCursorPos(&p))
	{
		*x = SCREEN_W / 2;
		*y = SCREEN_H / 2;
		return;
	}
	ScreenToClient(GetHWnd(), &p);
	*x = p.x;
	*y = p.y;
}

// 小地图统一缩放，保证 x/z 方向比例一致
static double mapScale(void)
{
	double sx = (MM_W - 12.0) / (double)(WORLD_MAX_X - WORLD_MIN_X);
	double sy = (MM_H - 18.0) / (double)(WORLD_MAX_Z - WORLD_MIN_Z);
	return (sx < sy) ? sx : sy;
}

// 世界 x -> 小地图像素 x
static int mapX(double x)
{
	double s = mapScale();
	double w = (double)(WORLD_MAX_X - WORLD_MIN_X) * s;
	double ox = MM_X + (MM_W - w) / 2.0;
	return (int)(ox + (x - WORLD_MIN_X) * s);
}

// 世界 z -> 小地图像素 y
static int mapY(double z)
{
	double s = mapScale();
	double h = (double)(WORLD_MAX_Z - WORLD_MIN_Z) * s;
	double oy = MM_Y + (MM_H - h) / 2.0;
	return (int)(oy + (z - WORLD_MIN_Z) * s);
}

// 从小地图上的玩家位置向边缘画一条射线（视野边界）
static void mapRay(int px, int py, double dx, double dy)
{
	double t = 1e9;
	if (dx > 1e-9)       t = (MM_X + MM_W - 4 - px) / dx;
	else if (dx < -1e-9) t = (MM_X + 4 - px) / dx;
	if (dy > 1e-9)
	{
		double ty = (MM_Y + MM_H - 4 - py) / dy;
		if (ty < t) t = ty;
	}
	else if (dy < -1e-9)
	{
		double ty = (MM_Y + 4 - py) / dy;
		if (ty < t) t = ty;
	}
	if (t < 0.0) t = 0.0;
	line(px, py, (int)(px + dx * t), (int)(py + dy * t));
}

void minimap(Enemy enemy[])
{
	setfillcolor(RGB(6, 16, 22));
	fillrectangle(MM_X, MM_Y, MM_X + MM_W, MM_Y + MM_H);

	// 墙体
	for (int i = 0; i < MAP_N; i++)
	{
		int x1 = mapX(g_map[i].x1);
		int y1 = mapY(g_map[i].z1);
		int x2 = mapX(g_map[i].x2);
		int y2 = mapY(g_map[i].z2);

		setfillcolor(i >= 10 ? RGB(30, 54, 64) : RGB(32, 92, 106));
		fillrectangle(x1, y1, x2, y2);
		setlinecolor(RGB(0, 120, 140));
		rectangle(x1, y1, x2, y2);
	}

	int px = mapX(clct[0]);
	int py = mapY(clct[2]);
	double yaw = Ang[0] * PI / 180.0;

	// 视野锥
	setlinecolor(RGB(0, 80, 95));
	mapRay(px, py, sin(yaw - 0.52), cos(yaw - 0.52));
	mapRay(px, py, sin(yaw + 0.52), cos(yaw + 0.52));

	// 靶子
	for (int i = 0; i < 6; i++)
	{
		int ex = mapX(enemy[i].lct[0]);
		int ey = mapY(enemy[i].lct[2]);
		COLORREF c = RGB(255, 80, 80);
		if (enemy[i].avi == 1)       c = RGB(0, 220, 120);
		else if (enemy[i].avi == 0)  c = RGB(255, 200, 40);

		setfillcolor(c);
		fillcircle(ex, ey, 3);
	}

	// 玩家：一个朝向当前 yaw 的小三角
	double fx = sin(yaw);
	double fy = cos(yaw);
	double rx = cos(yaw);
	double ry = -sin(yaw);
	POINT me[3] =
	{
		{ (LONG)(px + fx * 8),               (LONG)(py + fy * 8) },
		{ (LONG)(px - fx * 4 - rx * 4),      (LONG)(py - fy * 4 - ry * 4) },
		{ (LONG)(px - fx * 4 + rx * 4),      (LONG)(py - fy * 4 + ry * 4) }
	};
	setfillcolor(RGB(0, 255, 180));
	fillpolygon(me, 3);

	// 边框与标题
	setlinecolor(RGB(0, 140, 160));
	rectangle(MM_X, MM_Y, MM_X + MM_W, MM_Y + MM_H);
	setbkmode(TRANSPARENT);
	settextstyle(14, 0, _T("微软雅黑"));
	settextcolor(RGB(0, 170, 190));
	outtextxy(MM_X + 6, MM_Y - 18, _T("MAP"));
}

static void drawKey(int x, int y, const TCHAR* label, int on)
{
	setfillcolor(on ? RGB(0, 180, 160) : RGB(18, 38, 44));
	fillrectangle(x, y, x + 24, y + 24);
	setlinecolor(on ? RGB(120, 255, 220) : RGB(55, 90, 100));
	rectangle(x, y, x + 24, y + 24);
	settextcolor(on ? RGB(0, 20, 20) : RGB(150, 190, 195));
	outtextxy(x + 8, y + 3, label);
}

void stui(int keyb, int goal, int tm, int reloading)
{
	TCHAR buf[64];

	// 原版那把多边形手枪，形状和配色尽量没动
	setfillcolor(RGB(119, 136, 153));
	POINT pts[] = { {460, 500}, {540, 500}, {570, 600}, {430, 600} };
	fillpolygon(pts, 4);

	setfillcolor(RGB(105, 105, 105));
	POINT pts1[] = { {460, 533}, {470, 533}, {450, 600}, {440, 600} };
	fillpolygon(pts1, 4);
	POINT pts2[] = { {540, 533}, {560, 600}, {550, 600}, {530, 533} };
	fillpolygon(pts2, 4);

	setfillcolor(RGB(0, 0, 0));
	POINT pts3[] = { {492, 510}, {495, 492}, {505, 492}, {508, 510} };
	fillpolygon(pts3, 4);
	POINT pts4[] = { {430, 600}, {570, 600}, {560, 580}, {520, 580},
		{520, 590}, {480, 590}, {480, 580}, {440, 580} };
	fillpolygon(pts4, 8);

	setfillcolor(RGB(79, 79, 79));
	POINT pts5[] = { {430, 600}, {570, 600}, {560, 700}, {440, 700} };
	fillpolygon(pts5, 4);

	// 准星
	setlinecolor(RGB(150, 255, 210));
	circle(500, 400, 10);
	line(500, 384, 500, 392);
	line(500, 408, 500, 416);
	line(484, 400, 492, 400);
	line(508, 400, 516, 400);

	// 枪口火光
	if (gameNow() < g_flashUntil)
	{
		POINT fp[] = { {500, 372}, {512, 392}, {532, 400}, {512, 408},
			{500, 428}, {488, 408}, {468, 400}, {488, 392} };
		setfillcolor(RGB(255, 214, 96));
		fillpolygon(fp, 8);
	}

	// 命中标记
	if (gameNow() < g_hitUntil)
	{
		setlinecolor(RGB(255, 220, 70));
		line(490, 390, 510, 410);
		line(510, 390, 490, 410);
	}

	// 键盘指示
	setbkmode(TRANSPARENT);
	settextstyle(14, 0, _T("微软雅黑"));
	settextcolor(RGB(90, 135, 145));
	outtextxy(30, 652, _T("MOVE"));

	int kw = (keyb == 10 || keyb == 13 || keyb == 14);
	int ks = (keyb == 20 || keyb == 23 || keyb == 24);
	int ka = (keyb == 3 || keyb == 13 || keyb == 23);
	int kd = (keyb == 4 || keyb == 14 || keyb == 24);
	drawKey(59, 674, _T("W"), kw);
	drawKey(31, 704, _T("A"), ka);
	drawKey(59, 704, _T("S"), ks);
	drawKey(87, 704, _T("D"), kd);

	// 文字信息
	settextstyle(20, 0, _T("微软雅黑"));
	settextcolor(RGB(205, 238, 238));

	swprintf_s(buf, _countof(buf), _T("BULLET  %d / %d"), bullet, MAG_SIZE);
	outtextxy(140, 706, buf);

	swprintf_s(buf, _countof(buf), _T("SCORE  %d"), goal);
	outtextxy(440, 752, buf);

	swprintf_s(buf, _countof(buf), _T("TIME  %d"), tm);
	outtextxy(858, 768, buf);

	if (reloading)
	{
		settextcolor(RGB(255, 214, 96));
		outtextxy(430, 448, _T("RELOADING..."));
	}
}
