#include<graphics.h>
extern int sv;
extern float demagex;
extern float sw;
int set()
{
	ExMessage mouse;
	IMAGE img1, img2, img3;
	loadimage(&img1, _T("YANAMI.jpg"), 100, 100, 1);
	loadimage(&img2, _T("YAKISHIO.jpg"), 100, 100, 1);
	loadimage(&img3, _T("KOMARI.jpg"), 100, 100, 1);
	cleardevice();
	setbkmode(TRANSPARENT);
	setfillcolor(RGB(0, 245, 255));
	fillrectangle(100, 100, 200, 200);
	setfillcolor(RGB(0, 255, 127));
	fillrectangle(100, 300, 200, 400);
	setfillcolor(RGB(255, 125, 0));
	fillrectangle(100, 500, 200, 600);
	rectangle(700, 650, 900, 750);
	outtextxy(120, 125, _T("Speed"));
	outtextxy(125, 335, _T("Sen"));
	outtextxy(105, 535, _T("Demage"));
	settextcolor(BLACK);
	outtextxy(760, 680, _T("Back"));
	line(300, 200, 800, 200);
	line(300, 400, 800, 400);
	line(300, 600, 800, 600);

	line(300, 180, 300, 220);
	line(400,180,400,220);
	line(500,180,500,220);
	line(600,180,600,220);
	line(700,180,700,220);
	line(800,180,800,220);
	line(300,380,300,420);
	line(400,380,400,420);
	line(500,380,500,420);
	line(600,380,600,420);
	line(700,380,700,420);
	line(800,380,800,420);
	line(300,580,300,620);
	line(400,580,400,620);
	line(500,580,500,620);
	line(600,580,600,620);
	line(700,580,700,620);
	line(800,580,800,620);
	outtextxy(340, 160, _T("7"));
	outtextxy(440, 160, _T("8"));
	outtextxy(540, 160, _T("9"));
	outtextxy(640, 160, _T("10"));
	outtextxy(740, 160, _T("11"));
	outtextxy(340, 360, _T("4"));
	outtextxy(440, 360, _T("3"));
	outtextxy(540, 360, _T("2"));
	outtextxy(640, 360, _T("1.5"));
	outtextxy(740, 360, _T("1"));
	outtextxy(340, 560, _T("0.25x"));
	outtextxy(440, 560, _T("0.5x"));
	outtextxy(540, 560, _T("1x"));
	outtextxy(640, 560, _T("1.5x"));
	outtextxy(740, 560, _T("2x"));
	while (true)
	{
		peekmessage(&mouse, EX_MOUSE);
		if (mouse.message == WM_LBUTTONDOWN)
		{
			if (mouse.x >= 300 && mouse.x <= 800&&mouse.y>=100&&mouse.y<=600)
			{//ËÙ¶È
				if (mouse.y >= 100 && mouse.y <= 230)
				{
					if (mouse.x <= 400)
					{
						sv = 7;
						putimage(300, 100, &img1);
					}
					else if (mouse.x >= 400 && mouse.x <= 500)
					{
						sv = 8;
						putimage(400, 100, &img1);
					}
					else if (mouse.x >= 500 && mouse.x <= 600)
					{
						sv = 9;
						putimage(500, 100, &img1);
					}
					else if (mouse.x >= 600 && mouse.x <= 700)
					{
						sv = 10;
						putimage(600, 100, &img1);
					}
					else if (mouse.x >= 700 && mouse.x <= 800)
					{
						sv = 11;
						putimage(700, 100, &img1);
					}
				}
				else if (mouse.y >= 300 && mouse.y <= 430)
				{//ÁéÃô¶È
					if (mouse.x <= 400)
					{
						sw = 4;
						putimage(300, 300, &img2);
					}
					else if (mouse.x >= 400 && mouse.x <= 500)
					{
						sw = 3;
						putimage(400, 300, &img2);
					}
					else if (mouse.x >= 500 && mouse.x <= 600)
					{
						sw = 2;
						putimage(500, 300, &img2);
					}
					else if (mouse.x >= 600 && mouse.x <= 700)
					{
						sw = 1.5;
						putimage(600, 300, &img2);
					}
					else if (mouse.x >= 700 && mouse.x <= 800)
					{
						sw = 1;
						putimage(700, 300, &img2);
					}
				}
				else if (mouse.y >= 500 && mouse.y <= 630)
				{//ÉËº¦
					if (mouse.x <= 400)
					{
						demagex = 0.25;
						putimage(300, 500, &img3);
					}
					else if (mouse.x >= 400 && mouse.x <= 500)
					{
						demagex = 0.5;
						putimage(400, 500, &img3);
					}
					else if (mouse.x >= 500 && mouse.x <= 600)
					{
						demagex = 1;
						putimage(500, 500, &img3);
					}
					else if (mouse.x >= 600 && mouse.x <= 700)
					{
						demagex = 1.5;
						putimage(600, 500, &img3);
					}
					else if (mouse.x >= 700 && mouse.x <= 800)
					{
						demagex = 2;
						putimage(700, 500, &img3);
					}
				}
			}
			if (mouse.x >= 700 && mouse.x <= 900 && mouse.y >= 650 && mouse.y <= 750)
			{
				cleardevice();
				return 0;
			}
		}
	}
}