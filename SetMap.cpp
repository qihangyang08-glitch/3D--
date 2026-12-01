#include<stdio.h>
#include <stdlib.h>
int clct[3] = { 500,100,0};//玩家坐标,玩家眼高为100//还需设定人的半径，即投影面，为10
int wlocation[10][5][4][3];
//此世界坐标系中，xoz系为地平面，y为高度
struct Enemy//靶子结构体
{
	int life;//生命值
	int lct[3];//坐标
	int avi;
};
int**** SetMap(Enemy* enemy) 
{
	int**** cl = (int****)malloc(10 * sizeof(int***));
	if (cl == NULL)
	{
		return NULL; // 内存分配失败，返回NULL
	}
	int i, j, k, n, m, wd, s[8][3], a[4];
	for (i = 0; i < 10; i++) {
		cl[i] = (int***)malloc(5 * sizeof(int**));
		if (cl[i] == NULL) 
		{
			// 释放之前分配的内存
			for (j = 0; j < i; j++) {
				free(cl[j]);
			}
			free(cl);
			return NULL; // 内存分配失败，返回NULL
		}

		for (j = 0; j < 5; j++) 
		{
			cl[i][j] = (int**)malloc(4 * sizeof(int*));
			if (cl[i][j] == NULL)
			{
				// 释放之前分配的内存
				for (k = 0; k < 5; k++) 
				{
					free(cl[i][k]);
				}
				for (k = 0; k < 10; k++) 
				{
					free(cl[k]);
				}
				free(cl);
				return NULL; // 内存分配失败，返回NULL
			}

			for (k = 0; k < 4; k++) 
			{
				cl[i][j][k] = (int*)malloc(3 * sizeof(int));
				if (cl[i][j][k] == NULL) 
				{
					// 释放之前分配的内存
					for (k = 0; k < 4; k++) 
					{
						free(cl[i][j][k]);
					}
					for (k = 0; k < 5; k++) 
					{
						free(cl[i][k]);
					}
					for (k = 0; k < 10; k++) 
					{
						free(cl[k]);
					}
					free(cl);
					return NULL; // 内存分配失败，返回NULL
				}
			}
		}
	}
	//初始化
	//s[8][3]为立方体的八个点
	for (i = 0; i < 10; i++)
	{
		for (j = 0; j < 8; j++)
			for (k = 0; k < 3; k++)
				s[j][k] = 0;//初始化y轴为0
		if (i < 6)
		{
			wd = 250;
			if (i == 0 || i == 1)
			{
				s[0][2] = 500;
				s[0][0] = (i == 0) ? 250 : 2000;
			}
			else if (i == 2 || i == 3)
			{
				s[0][2] = 1000;
				s[0][0] = (i == 2) ? 0 : 2250;
			}
			else if (i == 4 || i == 5)
			{
				s[0][2] = 1750;
				s[0][0] = (i == 4) ? 250 : 2000;
			}
		}
		else
		{
			wd = 500;
			if (i == 6 || i == 7)
			{
				s[0][2] = 500;
				s[0][0] = (i == 6) ? 500 : 1500;
			}
			else if (i == 8 || i == 9)
			{
				s[0][2] = 1500;
				s[0][0] = (i == 8) ? 500 : 1500;
			}
		}
		for (m = 1; m < 8; m++)
		{
			//为其余七个点规定坐标
			switch (m % 4) 
			{
			case 0:
				s[m][0] = s[0][0];
				s[m][2] = s[0][2];
				break;
			case 1:
				s[m][0] = s[0][0] + wd;
				s[m][2] = s[0][2];
				break;
			case 2:
				s[m][0] = s[0][0] + wd;
				s[m][2] = s[0][2] + wd;
				break;
			case 3:
				s[m][0] = s[0][0];
				s[m][2] = s[0][2] + wd;
				break;
			}
			if (m >= 4)
				s[m][1] = wd;//统一分配y高度
		}
		for (j = 0; j < 5; j++)
		{
			//为每个面分配顶点序号
			for (n = 0; n < 4; n++)
				a[n] = 0;
			switch (j) 
			{
			case 0:
				a[0] = 0;
				a[1] = 4;
				a[2] = 5;
				a[3] = 1;
				break;
			case 1:
				a[0] = 2;
				a[1] = 6;
				a[2] = 7;
				a[3] = 3;
				break;
			case 2:
				a[0] = 3;
				a[1] = 7;
				a[2] = 4;
				a[3] = 0;
				break;
			case 3:
				a[0] = 1;
				a[1] = 5;
				a[2] = 6;
				a[3] = 2;
				break;
			case 4:
				a[0] = 4;
				a[1] = 7;
				a[2] = 6;
				a[3] = 5;
				break;
			}
			//为当前面的每个顶点分配对应顶点坐标
			for (n = 0; n < 4; n++)
				for (k = 0; k < 3; k++)
					wlocation[i][j][n][k] = s[a[n]][k];
		}
	}
	int m1,w[4], chge[3] = { 0 };
	w[3] = 1;
	chge[0] = clct[0];
	chge[1] = clct[1];
	chge[2] = clct[2];
	for(i=0;i<10;i++)
		for(j=0;j<4;j++)
			for(k=0;k<4;k++)
			{
				cl[i][j][k][0] = wlocation[i][j][k][0] - chge[0];
				cl[i][j][k][1] = wlocation[i][j][k][1] - chge[1];
				cl[i][j][k][2] = wlocation[i][j][k][2] - chge[2];
			}
	for (i = 0; i < 6; i++)
	{
		enemy[i].lct[0] -= chge[0];
		enemy[i].lct[1] -= chge[1];
		enemy[i].lct[2] -= chge[2];
	}
    return cl; // 返回指向四维数组首地址的指针
}
