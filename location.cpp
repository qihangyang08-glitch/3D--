#include <graphics.h>
#include<conio.h>
#include <stdio.h>
#include<math.h>
#include "keyboard.h"
extern  int clct[];
extern int sv;
#define cx clct[0]
#define cy clct[1] 
#define cz clct[2] 
struct Enemy//靶子结构体
{
	int life;//生命值
	int lct[3];//坐标
	int avi;
};
int judge(int x, int z, int**** cl);//对于当前玩家位置，判断若向x/z方向移动后会不会越界
void keymove(int x,int z, int**** cl,Enemy* enemy);//cl平移变换
int location(short keyb,int**** cl, Enemy* enemy)
{
	TCHAR lx[1000], lz[1000];
	int x=0, z=0;
	outtextxy(500, 690, _T("MOVE:"));
	switch (keyb)//此处用于计算键盘操作下的玩家坐标移动
	{
	case 13:
		z = (judge(0, sv, cl) == 1) ? sv : 0;
		x = (judge(-sv, 0, cl) == 1) ? -sv : 0;
		keymove(x, z, cl,enemy);
		outtextxy(596, 660, _T("^"));
		outtextxy(600, 670, _T("|"));
		outtextxy(580, 682, _T("----"));
		outtextxy(575, 682, _T("<"));
		break;
	case 14:
		z = (judge(0, sv, cl) == 1) ? sv : 0;
		x = (judge(sv, 0, cl) == 1) ? sv : 0;
		keymove(x, z, cl,enemy);
		outtextxy(596, 660, _T("^"));
		outtextxy(600, 670, _T("|"));
		outtextxy(600, 682, _T("----"));
		outtextxy(614, 682, _T(">"));
		break;
	case 23:
		z = (judge(0, -sv, cl) == 1) ? -sv : 0;
		x = (judge(-sv, 0, cl) == 1) ? -sv : 0;
		keymove(x, z, cl,enemy);
		outtextxy(597, 710, _T("_"));
		outtextxy(600, 705, _T("|"));
		outtextxy(580, 682, _T("----"));
		outtextxy(575, 682, _T("<"));
		break;
	case 24:
		z = (judge(0, -sv, cl) == 1) ? -sv : 0;
		x = (judge(sv, 0, cl) == 1) ? sv : 0;
		keymove(x, z, cl,enemy);
		outtextxy(597, 710, _T("_"));
		outtextxy(599, 705, _T("|"));
		outtextxy(600, 682, _T("----"));
		outtextxy(614, 682, _T(">"));
		break;
	case 10:
		z = (judge(0, sv, cl) == 1) ? sv : 0;
		keymove(x, z, cl,enemy);
		outtextxy(596, 660, _T("^"));
		outtextxy(600, 670, _T("|"));
		break;
	case 20:
		z = (judge(0, -sv, cl) == 1) ? -sv : 0;
		keymove(x, z, cl,enemy);
		outtextxy(597, 710, _T("_"));
		outtextxy(599, 705, _T("|"));
		break;
	case 3:
		x = (judge(-sv, 0, cl) == 1) ? -sv : 0;
		keymove(x, z, cl,enemy);
		outtextxy(580, 682, _T("----"));
		outtextxy(575, 682, _T("<"));
		break;
	case 4:
		x = (judge(sv, 0, cl) == 1) ? sv : 0;
		keymove(x, z, cl,enemy);
		outtextxy(600, 682, _T("----"));
		outtextxy(614, 682, _T(">"));
		break;
	}
	clct[0] += x;
	clct[2] += z;
	if(keyb== 66)
	{
		outtextxy(500, 200, _T("==reload=="));
		return 66;
	}
		//暂定，处理换弹
	return 0;
}
int judge(int x, int z, int**** cl)
{
	int i, j, k,x1,x2,z1,z2,A,B,C;
	float x0,z0,d;
	for(i=0;i<10;i++)
		for (j = 0; j < 4; j++)
		{
			x1 = cl[i][j][0][0]-x;
			z1 = cl[i][j][0][2]-z;
			x2 = cl[i][j][3][0]-x;
			z2 = cl[i][j][3][2]-z;
			A = z2 - z1;
			B = x1 - x2;
			C = -A * x1 - B * z1;
			x0 = (-A * C) / (B * B + A * A);
			z0 = (-B * C) / (B * B + A * A);
			if (x1 > x2)
			{
				k=x1;
				x1 = x2;
				x2 = k;
			}
			if (z1 > z2)
			{
				k = z1;
				z1 = z2;
				z2 = k;
			}
			if ( x0 >= x1 && x0 <= x2 && z0 >= z1 && z0 <= z2 )
			{
				d = abs(C) / sqrt(A * A + B * B);
				if (d < 10)
					return 0;
			}
		}
	return 1;
}
void keymove(int x, int z, int**** cl,Enemy* enemy)
{
	int chge[2] = { 0 },i,j,k,n,m1, w[4] ;
	chge[0] = -x;
	chge[1] = -z;
	for (i = 0; i < 10; i++)
	{
		for (j = 0; j < 4; j++)
		{
			for (k = 0; k < 4; k++)
			{

					cl[i][j][k][0] += chge[0];
					cl[i][j][k][2] += chge[1];
			}
		}
	}
	for (i = 0; i < 6; i++)
	{
		enemy[i].lct[0] += chge[0];
		enemy[i].lct[2] += chge[1];
	}
}
