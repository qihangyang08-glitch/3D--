#include<graphics.h>
#include <stdio.h>
void init(int lastscore)
{
	IMAGE cover;
	loadimage(&cover, _T("F:\\×÷Òµ\\3D\\¥¹¥¯¥ê©`¥ó¥·¥ç¥Ã¥È 2024-08-28 103115.jpg"),800,800,1);
	TCHAR ls[30];
	setbkcolor(WHITE);
	cleardevice();
	putimage(200, 0, &cover);
	setlinecolor(BLACK);
	setfillcolor(CYAN);
	fillrectangle(0, 200, 200, 300);
	setfillcolor(BLUE);
	fillrectangle(0, 400, 200, 500);
	setfillcolor(RGB(190, 190, 190));
	fillrectangle(0, 600, 200, 700);
	swprintf_s(ls, _countof(ls), _T("%d"), lastscore);
	setbkmode(TRANSPARENT);
	settextcolor(0xf02010);
	settextstyle(30, 0, _T("Î¢ÈíÑÅºÚ"));
	outtextxy(70, 100, _T("Last Score:"));
	outtextxy(200, 100, ls);
	outtextxy(50, 240, _T("NEW GAME"));
	settextcolor(RED);
	outtextxy(50, 440, _T("EXIT"));
	settextcolor(GREEN);
	outtextxy(50, 640, _T("SETTINGS"));
}