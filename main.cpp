#include "game.h"
#include "records.h"
#include <mmsystem.h>

#pragma comment(lib, "Winmm.lib")

/*
 * 主程序
 *
 * 和原版相比，主循环的骨架没变：初始化 -> 菜单 -> 游戏 -> 回菜单。
 * 变的是时间基准、输入和状态管理：
 *   - clock() 是“进程占用的 CPU 时间”，不是墙上时间，计时会飘；改用 GetTickCount()；
 *   - 鼠标每帧读绝对位置并锁回窗口中心，转头不再受窗口边界限制；
 *   - 换弹用“结束时间”判断，不会因为一直按 R 而永远换不完；
 *   - 子弹、得分、命中反馈都显式管理。
 */

double clct[3] = { 1250.0, EYE_H, 150.0 };
double Ang[2] = { 0.0, 0.0 };
int sv = 9;
float sw = 2.0f;
float demagex = 1.0f;
int bullet = MAG_SIZE;
DWORD g_flashUntil = 0;
DWORD g_hitUntil = 0;

DWORD gameNow(void)
{
	return GetTickCount();
}

int AssetPath(const TCHAR* name, TCHAR* out, int cap)
{
	TCHAR exe[MAX_PATH] = { 0 };
	GetModuleFileName(NULL, exe, (DWORD)_countof(exe));

	TCHAR* p = _tcsrchr(exe, _T('\\'));
	if (p)
		*p = 0;

	// 依次尝试：exe 目录、上一级、上两级、上三级、assets 子目录、当前工作目录
	static const TCHAR* sub[] =
	{
		_T(""), _T("\\.."), _T("\\..\\.."), _T("\\..\\..\\.."), _T("\\assets")
	};

	for (int i = 0; i < 5; i++)
	{
		_stprintf_s(out, cap, _T("%s%s\\%s"), exe, sub[i], name);
		if (GetFileAttributes(out) != INVALID_FILE_ATTRIBUTES)
			return 1;
	}

	_stprintf_s(out, cap, _T("%s"), name);
	if (GetFileAttributes(out) != INVALID_FILE_ATTRIBUTES)
		return 1;

	out[0] = 0;
	return 0;
}

static int g_musicOpen = 0;

static void MusicOpen(void)
{
	if (g_musicOpen)
		return;

	TCHAR path[MAX_PATH];
	if (!AssetPath(_T("老八.mp3"), path, MAX_PATH))
		return;

	// 有些系统对中文长路径的 MCI 支持不好，优先用 8.3 短路径
	TCHAR shortPath[MAX_PATH];
	const TCHAR* use = path;
	if (GetShortPathName(path, shortPath, (DWORD)_countof(shortPath)) > 0)
		use = shortPath;

	TCHAR cmd[1024];
	_stprintf_s(cmd, _countof(cmd), _T("open \"%s\" type mpegvideo alias bgm"), use);
	if (mciSendString(cmd, NULL, 0, NULL) != 0)
	{
		_stprintf_s(cmd, _countof(cmd), _T("open \"%s\" alias bgm"), use);
		if (mciSendString(cmd, NULL, 0, NULL) != 0)
			return;
	}
	g_musicOpen = 1;
}

static void MusicPlay(void)
{
	MusicOpen();
	if (!g_musicOpen)
		return;

	if (mciSendString(_T("play bgm repeat"), NULL, 0, NULL) != 0)
		mciSendString(_T("play bgm"), NULL, 0, NULL);
}

static void MusicStop(void)
{
	if (g_musicOpen)
		mciSendString(_T("stop bgm"), NULL, 0, NULL);
}

static void MusicClose(void)
{
	if (g_musicOpen)
	{
		mciSendString(_T("close bgm"), NULL, 0, NULL);
		g_musicOpen = 0;
	}
}

// 画靶子（原版的 draw，保留名字）
void draw(Enemy enemy)
{
	double vx, vy, vz;
	worldToView(enemy.lct[0], enemy.lct[1], enemy.lct[2], &vx, &vy, &vz);
	if (vz < NEAR_Z)
		return;

	// 被墙挡住就不画（原版没有遮挡，靶子会浮在墙前面）
	double dx = enemy.lct[0] - clct[0];
	double dy = enemy.lct[1] - clct[1];
	double dz = enemy.lct[2] - clct[2];
	double dist = sqrt(dx * dx + dy * dy + dz * dz);
	if (dist > 1e-6)
	{
		double o[3] = { clct[0], clct[1], clct[2] };
		double d[3] = { dx / dist, dy / dist, dz / dist };
		double tw = wallDistance(o, d, dist);
		if (tw > 0.0 && tw < dist - 30.0)
			return;
	}

	int sx = (int)(SCREEN_W / 2.0 + FOCAL * vx / vz);
	int sy = (int)(SCREEN_H / 2.0 - FOCAL * vy / vz);
	int r = (int)(FOCAL * 30.0 / vz);
	if (r < 1) r = 1;
	if (r > 220) r = 220;       // 防止贴脸时 GDI 画一个巨大的圆

	COLORREF c = RGB(255, 70, 70);
	if (enemy.avi == 1)      c = RGB(0, 220, 120);
	else if (enemy.avi == 0) c = RGB(255, 200, 40);

	setfillcolor(c);
	fillcircle(sx, sy, r);
	setlinecolor(RGB(20, 60, 60));
	circle(sx, sy, r);

	if (r > 8)
	{
		setfillcolor(RGB(20, 40, 40));
		fillcircle(sx, sy, r / 3);
	}

	// 命中闪白
	if (gameNow() < enemy.flash)
	{
		setfillcolor(RGB(255, 240, 120));
		fillcircle(sx, sy, r * 3 / 4);
	}

	// 剩余血量小格
	if (r >= 9)
	{
		int pipW = (r * 2) / 5;
		if (pipW < 2) pipW = 2;
		for (int i = 0; i < 4; i++)
		{
			if (i < enemy.life)
				setfillcolor(c);
			else
				setfillcolor(RGB(220, 225, 225));
			fillrectangle(sx - r + i * (pipW + 2), sy + r + 4,
				sx - r + i * (pipW + 2) + pipW, sy + r + 7);
		}
	}
}

static void PlayGame(void)
{
	Enemy enemy[6];
	ResetEnemies(enemy);

	short goal = 0;
	bullet = MAG_SIZE;
	clct[0] = 1250.0;
	clct[1] = EYE_H;
	clct[2] = 150.0;
	Ang[0] = 0.0;
	Ang[1] = 0.0;
	g_flashUntil = 0;
	g_hitUntil = 0;

	TCHAR path[MAX_PATH];
	IMAGE eight;
	int hasEight = AssetPath(_T("牢八.png"), path, MAX_PATH);
	if (hasEight)
		loadimage(&eight, path, 300, 320, 1);

	mouseShow(0);
	flushmessage(EX_MOUSE);

	ExMessage m;
	while (peekmessage(&m, EX_MOUSE))
	{
		// 清掉菜单上残留的鼠标消息
	}

	// 把光标锁在窗口中心
	POINT center;
	center.x = SCREEN_W / 2;
	center.y = SCREEN_H / 2;
	ClientToScreen(GetHWnd(), &center);
	SetCursorPos(center.x, center.y);

	DWORD start0 = gameNow();
	DWORD last = start0;
	DWORD reloadEnd = 0;
	int reloading = 0;
	int tm = 0;
	int keyb = 0;
	int escaped = 0;

	BeginBatchDraw();
	MusicPlay();

	while (tm < GAME_SECONDS)
	{
		DWORD frameStart = gameNow();

		// 相对鼠标：读当前位置，算和窗口中心的差，再锁回去
		if (GetForegroundWindow() == GetHWnd())
		{
			int mx, my;
			mousePos(&mx, &my);
			int dx = mx - SCREEN_W / 2;
			int dy = my - SCREEN_H / 2;

			if (dx != 0 || dy != 0)
			{
				if (dx > 140) dx = 140;
				if (dx < -140) dx = -140;
				if (dy > 140) dy = 140;
				if (dy < -140) dy = -140;

				angle(dx, dy);

				POINT c;
				c.x = SCREEN_W / 2;
				c.y = SCREEN_H / 2;
				ClientToScreen(GetHWnd(), &c);
				SetCursorPos(c.x, c.y);
			}
		}

		int fire = 0;
		while (peekmessage(&m, EX_MOUSE))
		{
			if (m.message == WM_LBUTTONDOWN)
				fire = 1;
		}

		if (GetKeyState(VK_ESCAPE) < 0)
		{
			escaped = 1;
			break;
		}

		keyb = kmove();

		// 换弹：R 或者打空；按住 R 不会反复重置计时
		if ((keyb == 66 || GetKeyState('R') < 0) && !reloading)
		{
			reloading = 1;
			reloadEnd = gameNow() + RELOAD_MS;
		}
		if (!reloading && bullet <= 0)
		{
			reloading = 1;
			reloadEnd = gameNow() + RELOAD_MS;
		}
		if (reloading && gameNow() >= reloadEnd)
		{
			reloading = 0;
			bullet = MAG_SIZE;
		}

		DWORD now = gameNow();
		double dt = (now - last) / 1000.0;
		last = now;
		if (dt < 0.0) dt = 0.0;
		if (dt > 0.05) dt = 0.05;

		location(keyb, dt);

		if (fire && !reloading && bullet > 0 && GetForegroundWindow() == GetHWnd())
		{
			bullet--;
			g_flashUntil = gameNow() + 60;
			hit(enemy, &goal);
		}

		tm = (int)((gameNow() - start0) / 1000);

		imageN();
		for (int i = 0; i < 6; i++)
			draw(enemy[i]);
		minimap(enemy);
		stui(keyb, goal, tm, reloading);

		if (tm > 95)
		{
			settextstyle(26, 0, _T("微软雅黑"));
			settextcolor(RGB(255, 220, 100));
			outtextxy(404, 188, _T("Come On!!!"));
			if (hasEight)
				putimage(350, 220, &eight);
		}

		FlushBatchDraw();

		DWORD cost = gameNow() - frameStart;
		if (cost < 16)
			Sleep(16 - cost);
	}

	EndBatchDraw();
	MusicStop();
	mouseShow(1);

	AddRecord(goal);

	// 结算画面
	setbkcolor(WHITE);
	cleardevice();
	setbkmode(TRANSPARENT);

	settextstyle(52, 0, _T("微软雅黑"));
	settextcolor(escaped ? RGB(200, 40, 40) : RGB(0, 110, 125));
	outtextxy(350, 280, escaped ? _T("GAME OVER") : _T("TIME UP"));

	TCHAR buf[64];
	settextstyle(28, 0, _T("微软雅黑"));
	settextcolor(RGB(30, 45, 50));
	swprintf_s(buf, _countof(buf), _T("SCORE  %d"), goal);
	outtextxy(430, 370, buf);

	settextstyle(15, 0, _T("微软雅黑"));
	settextcolor(RGB(110, 120, 125));
	outtextxy(390, 430, _T("RETURNING TO MENU..."));

	Sleep(1200);
	flushmessage(EX_MOUSE);
}

int main(void)
{
	SetProcessDPIAware();
	SetMap();
	initgraph(SCREEN_W, SCREEN_H);
	SetWindowText(GetHWnd(), _T("3D 狂暴牢八"));
	setbkcolor(WHITE);

	while (true)
	{
		int choice = init();
		if (choice == 0)
			break;                  // 退出
		if (choice == 2)
		{
			set();                  // 设置
			continue;
		}
		PlayGame();                 // 新游戏
	}

	MusicClose();
	closegraph();
	return 0;
}
