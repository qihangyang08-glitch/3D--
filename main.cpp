#include<stdio.h>
#include<stdlib.h>
#include<graphics.h>
#include<time.h>
#include<Windows.h>
#include<math.h>
#include<mmsystem.h>
#include"angle.h"
#include"ui.h"
#include<conio.h>
#include"keyboard.h"
#include"location.h"
#include"SetMap.h"
#include "freemap.h"
#include "imageN.h"
#include "hit.h"
#include "init.h"
#include"setting.h"
#pragma comment(lib,"Winmm.lib")
extern  int clct[];
extern int bullet;
extern double Ang[];
extern int scf;
void draw(struct Enemy enemy);
struct Enemy//靶子结构体
{
	int life;//生命值
	int lct[3];//坐标
	int avi;
};
int lastscore = 0;
int sv;//线速度
float sw;//角速度
float demagex;
int main()
{
	demagex = 1;
	sv = 9;
	sw = 2;
	int n = 0;
	struct Enemy enemy[6];
	short goal;
	short* G = &goal;
	TCHAR clx[100], cly[100],GOAL[100];
	clock_t start, start0, fps = 20, start1;
	int tm = 0, keyb, mx0, my0, mx, my, i;
	ExMessage mouse, mouse0;
	TCHAR watch[100], Bullets[100];
	IMAGE eight;
	mciSendString(_T("open 老八.mp3"), NULL, 0, NULL);
	loadimage(&eight, _T("牢八.png"), 300, 320, 1);
	initgraph(1000, 800);//创建窗口
	while(true)
	{
		enemy[0] = { 4,{125,100,2000},1 };
		enemy[1] = { 4, { 1150,100,2000 }, 1 };
		enemy[2] = { 4, { 1350,100,2000 }, 1 };
		enemy[3] = { 4, { 2375,100,2000 }, 1 };
		enemy[4] = { 4, { 0,100,1350 }, 1 };
		enemy[5] = { 4, { 2500,100,1350 }, 1 };;//靶子初始化
		flushmessage(EX_MOUSE);
		init(lastscore);
		while (true)
		{
			flushmessage(EX_MOUSE);
			getmessage(&mouse, EX_MOUSE);
			if (mouse.message == WM_LBUTTONDOWN)
			{
				printf("|%d|", n);
				printf("//%d/%d//\n", mouse.x, mouse.y);
				if (mouse.x >= 0 && mouse.x <= 200 && mouse.y >= 200 && mouse.y <= 300)
					break;
				else if (mouse.x >= 0 && mouse.x <= 200 && mouse.y >= 400 && mouse.y <= 500)
				{
					closegraph();
					return 0;
				}
				else if (mouse.x >= 0 && mouse.x <= 200 && mouse.y >= 600 && mouse.y <= 700)
				{
					set();
					init(lastscore);
				}
				n++;
			}
		}
		if (mouse.x >= 0 && mouse.x <= 200 && mouse.y >= 200 && mouse.y <= 300)
		{
			tm = 0;
			int**** cl = SetMap(enemy);//初始化地图
			settextstyle(10, 0, _T("微软雅黑"));
			start = clock();
			start0 = start;
			start1 = start0;
			peekmessage(&mouse0, EX_MOUSE);//获得鼠标初始位置
			mx0 = mouse0.x;
			my0 = mouse0.y;
			mx = mx0;
			my = my0;
			goal = 0;
			short gun = 1;
			bullet = 15;
			mciSendString(_T("play 老八.mp3"), NULL, 0, NULL);
			BeginBatchDraw();
			settextstyle(20, 0, _T("微软雅黑"));
			stui();//初始界面
			while (tm < 100)//循环刷新while((clock()-start0)/1000<100)//限时游戏
			{
				if (tm > 95)
				{
					outtextxy(300, 300, _T("Come On!!!"));
					putimage(350, 240, &eight);
				}
				if ((clock() - start) > fps)
				{
					start = clock();//刷新时间
					cleardevice();
					tm = (int)((clock() - start0) / 1000);
					swprintf_s(watch, _countof(watch), _T("%d"), tm);//计时器输出
					outtextxy(950, 780, watch);//计时器
					outtextxy(100, 720, _T("Bullet:"));
					swprintf_s(Bullets, _countof(Bullets), _T("%d"), bullet);
					outtextxy(150, 720, Bullets);
					keyb = kmove();//更新人物坐标
					if (keyb == 33)
					{
						tm = 100;
					}
					int x = location(keyb, cl, enemy);
					if (x == 66 || bullet == 0)
					{//若当前需要换弹
						start1 = clock();//记录当前时间
						gun = 0;//武器关闭状态
						bullet = 15;
					}
					if ((int)(start - start1) / 1000 < 3)
					{
						gun = 0;
						outtextxy(500, 400, _T("RELOADING!"));
					}
					else
						gun = 1;
					if (peekmessage(&mouse, EX_MOUSE) == 1)
					{
						flushmessage(EX_MOUSE);
						if ((angle(mouse, mx, my, cl, enemy) == 1) && gun == 1)
						{
							bullet -= 1;
							hit(enemy, cl, G);//命中判定
						}
					}

					for (i = 0; i < 6; i++)
					{
						draw(enemy[i]);
					}
					imageN(cl, mouse, my);//生成新画面
					outtextxy(450, 750, _T("SCORE:"));
					swprintf_s(GOAL, _countof(GOAL), _T("%d"), goal);
					outtextxy(500, 750, GOAL);
					Ang[0] = mx - mx0;
					Ang[1] = my - my0;
					peekmessage(&mouse, EX_MOUSE);
					mx = mouse.x;
					my = mouse.y;
					swprintf_s(clx, _countof(clx), _T("%.0lf"), Ang[0]);
					swprintf_s(cly, _countof(cly), _T("%.0lf"), Ang[1]);
					outtextxy(700, 750, clx);
					outtextxy(700, 780, cly);
					stui();//填充新屏幕
					EndBatchDraw();
				}
			}
			freemap(cl);
			cleardevice();
			lastscore = goal;
			n++;
		}
	}
	return 0;
}
void draw(struct Enemy enemy)
{
	//进行靶坐标的绘制
	int i, j, x, y, z;
	double d, r;
	double p[2] = { 0 };
	switch (enemy.avi)
	{
	case 1:
		setfillcolor(RGB(193, 255, 193));
		break;
	case 0:
		setfillcolor(RGB(218, 165, 32));
		break;
	case -1:
		setfillcolor(RGB(255, 0, 0));
		break;
	default:
		setfillcolor(RGB(28, 28, 28));
		break;
	}
	x = enemy.lct[0];
	y = enemy.lct[1];
	z = enemy.lct[2];
	if (z > 0)
	{
		d = sqrt(x * x + z * z);
		p[0] = (enemy.lct[0]*500) / d + 500;
		p[1] = 400 - (enemy.lct[1]*500) / d;//透视
		r = 500 * 30 / d;
		fillcircle(p[0], p[1], r);
	}
}