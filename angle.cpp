#include<stdio.h>
#include<graphics.h>
#include<conio.h>
#include<math.h>
#define PI 3.14159265
typedef struct 
{
	double m[3][3];
} Matrix3x3;
struct Enemy//靶子结构体
{
	int life;//生命值
	int lct[3];//坐标
	int avi;
};
double Ang[2];
extern int mx0, my0;
extern float sw;
void anglemove(int**** cl, double y,Enemy* enemy);
int angle(ExMessage mouse,int mx,int my,int**** cl,Enemy* enemy)
{
	double x, y;
	switch (mouse.message)
	{
	case WM_MOUSEMOVE:
		y = -(mouse.x - mx) / sw;
		anglemove(cl, y,enemy);
		mx = mouse.x;
		my = mouse.y;
		break;
	case WM_LBUTTONDOWN:
		return 1;//fire()击中判定；
		break;
	}
	//y = -(mouse.x - mx) / sw;
	//anglemove(cl, y, enemy);
	return 0;
}
void anglemove(int**** cl, double y,Enemy* enemy)
{
	int i, j, k, n;
	Matrix3x3 rx, ry;
	double	 a[3] = { 0 }, sy, cy, sx, cx;//变换矩阵
	cy = cos(y*PI / 180);
	sy = sin(y*PI / 180);
	ry.m[0][0] = cy;
	ry.m[0][2] = sy;
	ry.m[1][1] = 1.0;
	ry.m[2][0] = -sy;
	ry.m[2][2] = cy;
	ry.m[0][1] = 0;
	ry.m[1][0] = 0;
	ry.m[1][2] = 0;
	ry.m[2][1] = 0;
	//z轴的旋转矩阵

	for(i=0;i<10;i++)
		for(j=0;j<4;j++)
			for (k = 0; k < 4; k++)
			{
				a[0] = ry.m[0][0] * cl[i][j][k][0] + ry.m[0][1] * cl[i][j][k][1] + ry.m[0][2] * cl[i][j][k][2];
				a[1] = ry.m[1][0] * cl[i][j][k][0] + ry.m[1][1] * cl[i][j][k][1] + ry.m[1][2] * cl[i][j][k][2];
				a[2] = ry.m[2][0] * cl[i][j][k][0] + ry.m[2][1] * cl[i][j][k][1] + ry.m[2][2] * cl[i][j][k][2];
				cl[i][j][k][0] = a[0];
				cl[i][j][k][1] = a[1];
				cl[i][j][k][2] = a[2];
			}
	for (i = 0; i < 6; i++)
	{
		a[0] = ry.m[0][0] * enemy[i].lct[0] + ry.m[0][1] * enemy[i].lct[1] + ry.m[0][2] * enemy[i].lct[2];
		a[1] = ry.m[1][0] * enemy[i].lct[0] + ry.m[1][1] * enemy[i].lct[1] + ry.m[1][2] * enemy[i].lct[2];
		a[2] = ry.m[2][0] * enemy[i].lct[0] + ry.m[2][1] * enemy[i].lct[1] + ry.m[2][2] * enemy[i].lct[2];
		enemy[i].lct[0] = a[0];
		enemy[i].lct[1] = a[1];
		enemy[i].lct[2] = a[2];
	}
}
/*	rx.m[0][0] = 1.0;
	rx.m[1][1] = cx;
	rx.m[1][2] = -sx;
	rx.m[2][1] = sx;
	rx.m[2][2] = cx;
	rx.m[0][1] = 0;
	rx.m[0][2] = 0;
	rx.m[1][0] = 0;
	rx.m[2][0] = 0;




				a[0] = rx.m[0][0] * cl[i][j][k][0] + rx.m[0][1] * cl[i][j][k][1] + rx.m[0][2] * cl[i][j][k][2];
				a[1] = rx.m[1][0] * cl[i][j][k][0] + rx.m[1][1] * cl[i][j][k][1] + rx.m[1][2] * cl[i][j][k][2];
				a[2] = rx.m[2][0] * cl[i][j][k][0] + rx.m[2][1] * cl[i][j][k][1] + rx.m[2][2] * cl[i][j][k][2];
				cl[i][j][k][0] = a[0];
				cl[i][j][k][1] = a[1];
				cl[i][j][k][2] = a[2];
*/