#include<graphics.h>
#include <math.h>
#include<time.h>
struct Enemy//靶子结构体
{
	int life;//生命值
	int lct[3];//坐标
	int avi;
};
int demage = 1;
extern float demagex;
void hit(struct Enemy enemy[],int**** cl,short* G)
{
	int i, j, k;
	float d;//靶心距射线，考虑c的前面
	setfillcolor(RGB(255,193,37));
	int pts[] = { 300, 200,  500, 350, 700 , 200,550,400,700,600,500,450, 300,600,450,400};
	solidpolygon((POINT*)pts, 8);
	for (i = 0; i < 6; i++)
	{
		d = sqrt(enemy[i].lct[0] * enemy[i].lct[0] + enemy[i].lct[1] * enemy[i].lct[1]);
		if (d <= 5)
		{
			enemy[i].life -= 4*demage*demagex;
		}
		else if (d > 5 && d <= 30)
			enemy[i].life -= demage*demagex;
		if (enemy[i].life <= 0)
		{
			enemy[i].life = 4;
			*G += (3 + enemy[i].avi);
			enemy[i].avi-=1;
		}
	}
}