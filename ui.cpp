#include"ui.h"
#include<graphics.h>
#include<conio.h>
#include <stdio.h>
int bullet;
void stui()
{
	setfillcolor(RGB(119, 136, 153));
	POINT pts[] = { {460,500}, {540,500},{570,600}, {430,600} };
	fillpolygon(pts, 4);
	setfillcolor(RGB(105, 105, 105));
	POINT pts1[] = { {460,533},{470,533},{450,600}, {440,600} };
	fillpolygon(pts1, 4);
	POINT pts2[] = { {540,533},{560,600},{550,600},{530,533} };
	fillpolygon(pts2, 4);
	setfillcolor(RGB(0, 0, 0));
	POINT pts3[] = { {492,510},{495,492},{505,492},{508,510} };
	fillpolygon(pts3, 4);
	POINT pts4[] = { {430,600},{570,600},{560,580},{520,580},{520,590},{480,590},{480,580},{440,580} };
	fillpolygon(pts4, 8);
	setfillcolor(RGB(79, 79, 79));
	POINT pts5[] = { {430,600},{570,600}, {560,700},{440,700} };
	fillpolygon(pts5, 4);
	line(0, 600, 1000, 600);
	circle(500, 400, 10);
	circle(500, 400, 1);
	outtextxy(100, 760, _T("Goals:"));
	outtextxy(890, 780, _T("Time:"));
}