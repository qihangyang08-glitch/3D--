#include<math.h>
#include<graphics.h>
#include<stdlib.h>
#include"SetMap.h"
#include"location.h"
#define PI 3.14159265
struct linkpoint
{
	float point[2];
	struct linkpoint* next;
};
typedef struct
{
	double m[3][3];
} Matrix3x3;

void imageN( int**** cl,ExMessage mouse,int my)
{
	setfillcolor(CYAN);
	//在此函数中实现坐标变换和透视投影
	int  i, j, k,kk, n1 = 0, m1, m2, m3, m4;
	int* points;
	int n = 0;//节点
	float d, x, y, z;//距离，x，z
	float delta, itsec[3] = { 0 };//Δ，交点坐标
	float A, B, C, limit[4][3] = { 1,0,500,0,1,-400,1,0,-500,0,1,400 };//边线方程,逆矩阵			
	struct linkpoint* head = NULL;
	struct linkpoint* q = NULL;
	struct linkpoint* v = NULL;
	struct linkpoint* p = NULL;
	int cll[10][5][4][3];
	//裁剪
	for (i = 0; i < 10; i++)
		for (j = 0; j < 5; j++)
			for (k = 0; k < 4; k++)
				for (n = 0; n < 3; n++)
					cll[i][j][k][n] = cl[i][j][k][n];
	/*

	Matrix3x3 rx;
	float cx, sx, a[3] = { 0 };
	if (mouse.message == 0x0200)
	{
		x = -(mouse.y - my) / 2;
		cx = cos(x * PI / 180);
		sx = sin(x * PI / 180);
		rx.m[0][0] = 1.0;
		rx.m[1][1] = cx;
		rx.m[1][2] = -sx;
		rx.m[2][1] = sx;
		rx.m[2][2] = cx;
		rx.m[0][1] = 0;
		rx.m[0][2] = 0;
		rx.m[1][0] = 0;
		rx.m[2][0] = 0;
		for (i = 0; i < 10; i++)
			for (j = 0; j < 4; j++)
				for (k = 0; k < 4; k++)
				{
					a[0] = rx.m[0][0] * cll[i][j][k][0] + rx.m[0][1] * cll[i][j][k][1] + rx.m[0][2] * cll[i][j][k][2];
					a[1] = rx.m[1][0] * cll[i][j][k][0] + rx.m[1][1] * cll[i][j][k][1] + rx.m[1][2] * cll[i][j][k][2];
					a[2] = rx.m[2][0] * cll[i][j][k][0] + rx.m[2][1] * cll[i][j][k][1] + rx.m[2][2] * cll[i][j][k][2];
					cll[i][j][k][0] = a[0];
					cll[i][j][k][1] = a[1];
					cll[i][j][k][2] = a[2];
				}
	}*/

	for (i =0; i < 10; i++)
	{
		for (j = 0; j < 4; j++)
		{
			n = 0;
			m1 = 0;
			p = (struct linkpoint*)malloc(sizeof(struct linkpoint));
			head = p;
			for (k = 0; k < 4; k++)
			{
				x = cll[i][j][k][0];
				y = cll[i][j][k][1];
				z = cll[i][j][k][2];
				if (z >= 0)//若全部在视野前，则计算该点与人物之间连线和屏幕的交点
				{
					d = sqrt(x * x + z * z);
					p->point[0] = (500.0 * cll[i][j][k][0]) / d;
					p->point[1] = (500.0 * cll[i][j][k][1]) / d;//透视
					n++;
					if (k != 3)
					{
						q = (struct linkpoint*)malloc(sizeof(struct linkpoint));
						p->next = q;
						q->next = NULL;
						p = q;
					}
				}
				//否则
				else if(z<0)
				{
					if (cll[i][j][(k == 3) ? 0 : (k + 1)][2] > 0)
					{//求该点与相邻两点的构成的线与平面的交点坐标代替该坐标输入链表
						kk = (k == 3) ? 0 : (k + 1);
						A = cll[i][j][kk][2] - cll[i][j][k][2];
						B = cll[i][j][k][0] - cll[i][j][kk][0];
						C = -A * cl[i][j][k][0] - B * cl[i][j][k][2];
						//x = cl[i][j][kk][0] + (cl[i][j][kk][0] - cl[i][j][k][0]) * (cl[i][j][kk][2]) / (cl[i][j][kk][2] - cl[i][j][k][2]);
						//y = cl[i][j][kk][1] + (cl[i][j][kk][1] - cl[i][j][k][1]) * (cl[i][j][kk][2]) / (cl[i][j][kk][2] - cl[i][j][k][2]);
						x = -C / A;
						y = cll[i][j][k][1];
						d = fabs(x);
						p->point[0] = (500 * x) / d;
						p->point[1] = (500 * y) / d;
						n++;
						if (k != 3)
						{
							q = (struct linkpoint*)malloc(sizeof(struct linkpoint));
							p->next = q;
							q->next = NULL;
							p = q;
						}
					}
					if (cll[i][j][(k == 0) ? 3 : (k - 1)][2] > 0)
					{
						kk = (k == 0) ? 3 : (k - 1);
						A = cll[i][j][kk][2] - cll[i][j][k][2];
						B = cll[i][j][k][0] - cll[i][j][kk][0];
						C = -A * cll[i][j][k][0] - B * cll[i][j][k][2];
						//x = cl[i][j][kk][0] + (cl[i][j][kk][0] - cl[i][j][k][0]) * (cl[i][j][kk][2]) / (cl[i][j][kk][2] - cl[i][j][k][2]);
						//y = cl[i][j][kk][1] + (cl[i][j][kk][1] - cl[i][j][k][1]) * (cl[i][j][kk][2]) / (cl[i][j][kk][2] - cl[i][j][k][2]);
						x = -C / A;
						y = cll[i][j][k][1];
						d = fabs(x);
						p->point[0] = (500 * x) / d;
						p->point[1] = (500 * y) / d;
						n++;
						if (k != 3)
						{
							q = (struct linkpoint*)malloc(sizeof(struct linkpoint));
							p->next = q;
							q->next = NULL;
							p = q;
						}
					}
				}
			}//为初始的四个点创建链表
			p->next = head;
			p = head;//第一次
			m3 = 0;
			n1 = 0;
			points = (int*)malloc(n * 2 * sizeof(int));
			if (n >=3)
			{
				for (m2 = 0; m2 < n; m2++)
				{
					*(points + n1) = (int)((p->point[0]) + 500);
					*(points + n1 + 1) = (int)(400 - (p->point[1]));
					p = p->next;
					n1 += 2;
				}
				solidpolygon((POINT*)points, 4);
			}


			//释放该链表
			p = head;
			for (m2 = 0; m2 < n; m2++)
			{
				q = p->next;
				free(p);
				p = q;
			}
		}
	}
}