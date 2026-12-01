#include "game.h"
#include <string.h>

/*
 * 场景渲染
 *
 * 原版的投影是 p = 500 * x / sqrt(x*x + z*z)：
 *   - 它只用 xz 平面距离，不是真正的深度；
 *   - 所有面按数组顺序直接画，近处的墙会被远处的墙盖住；
 *   - 没有近平面裁剪，绕到墙后面就会画出鬼影。
 *
 * 这里保留“纯 C + EasyX 多边形填充”的做法，但把流程补完整：
 *   世界坐标 -> 相机空间 -> 近平面裁剪 -> 透视投影 -> 按深度从远到近画。
 */

struct FaceDraw
{
	POINT pts[8];
	int n;
	double depth;
	COLORREF color;
};

// 画一条世界空间里的线段（地面网格用），必要时裁剪到近平面
static void drawWorldLine(double x1, double y1, double z1,
	double x2, double y2, double z2)
{
	double ax, ay, az, bx, by, bz;
	worldToView(x1, y1, z1, &ax, &ay, &az);
	worldToView(x2, y2, z2, &bx, &by, &bz);

	if (az < NEAR_Z && bz < NEAR_Z)
		return;

	if (az < NEAR_Z)
	{
		double t = (NEAR_Z - az) / (bz - az);
		ax += (bx - ax) * t;
		ay += (by - ay) * t;
		az = NEAR_Z;
	}
	else if (bz < NEAR_Z)
	{
		double t = (NEAR_Z - bz) / (az - bz);
		bx += (ax - bx) * t;
		by += (ay - by) * t;
		bz = NEAR_Z;
	}

	int sx1 = (int)(SCREEN_W / 2.0 + FOCAL * ax / az);
	int sy1 = (int)(SCREEN_H / 2.0 - FOCAL * ay / az);
	int sx2 = (int)(SCREEN_W / 2.0 + FOCAL * bx / bz);
	int sy2 = (int)(SCREEN_H / 2.0 - FOCAL * by / bz);
	line(sx1, sy1, sx2, sy2);
}

// 地面网格：给“上下看”一个可靠的参照，否则抬头低头只有黑色
static void drawFloor(void)
{
	int x, z;

	setlinecolor(RGB(170, 210, 215));
	for (x = WORLD_MIN_X; x <= WORLD_MAX_X; x += 250)
		drawWorldLine(x, 0, WORLD_MIN_Z, x, 0, WORLD_MAX_Z);
	for (z = WORLD_MIN_Z; z <= WORLD_MAX_Z; z += 250)
		drawWorldLine(WORLD_MIN_X, 0, z, WORLD_MAX_X, 0, z);

	// 场地边界描边
	setlinecolor(RGB(0, 145, 160));
	drawWorldLine(WORLD_MIN_X, 0, WORLD_MIN_Z, WORLD_MAX_X, 0, WORLD_MIN_Z);
	drawWorldLine(WORLD_MIN_X, 0, WORLD_MAX_Z, WORLD_MAX_X, 0, WORLD_MAX_Z);
	drawWorldLine(WORLD_MIN_X, 0, WORLD_MIN_Z, WORLD_MIN_X, 0, WORLD_MAX_Z);
	drawWorldLine(WORLD_MAX_X, 0, WORLD_MIN_Z, WORLD_MAX_X, 0, WORLD_MAX_Z);
}

// 简单的方向光 + 距离雾，让立方体的几个面能区分开
static COLORREF faceColor(int box, double nx, double ny, double nz, double depth)
{
	double lx = 0.36, ly = 0.86, lz = 0.36;
	double ll = sqrt(lx * lx + ly * ly + lz * lz);
	lx /= ll; ly /= ll; lz /= ll;

	double light = nx * lx + ny * ly + nz * lz;
	if (light < 0.0) light = 0.0;

	double k = 0.62 + 0.38 * light;

	// 白底配色：中央高台是浅青色，外墙是浅灰蓝
	double br = 75, bg = 180, bb = 190;
	if (box >= 10)
	{
		br = 175; bg = 188; bb = 195;
	}

	double fog = depth / 5000.0;
	if (fog > 0.45) fog = 0.45;

	int r = (int)(br * k * (1 - fog) + 250 * fog);
	int g = (int)(bg * k * (1 - fog) + 252 * fog);
	int b = (int)(bb * k * (1 - fog) + 252 * fog);

	if (r > 255) r = 255;
	if (g > 255) g = 255;
	if (b > 255) b = 255;
	return RGB(r, g, b);
}

void imageN(void)
{
	static FaceDraw fds[MAP_N * FACE_N];
	int count = 0;

	setbkcolor(WHITE);
	cleardevice();
	drawFloor();

	for (int i = 0; i < MAP_N; i++)
	{
		for (int f = 0; f < FACE_N; f++)
		{
			int (*vv)[3] = g_wlocation[i][f];
			double p[4][3];

			for (int v = 0; v < 4; v++)
				for (int c = 0; c < 3; c++)
					p[v][c] = (double)vv[v][c];

			// 面法线（用前三个顶点）
			double ux = p[1][0] - p[0][0];
			double uy = p[1][1] - p[0][1];
			double uz = p[1][2] - p[0][2];
			double wx = p[2][0] - p[0][0];
			double wy = p[2][1] - p[0][1];
			double wz = p[2][2] - p[0][2];

			double nx = uy * wz - uz * wy;
			double ny = uz * wx - ux * wz;
			double nz = ux * wy - uy * wx;
			double nl = sqrt(nx * nx + ny * ny + nz * nz);
			if (nl < 1e-9)
				continue;
			nx /= nl; ny /= nl; nz /= nl;

			// 面中心
			double cx = (p[0][0] + p[1][0] + p[2][0] + p[3][0]) / 4.0;
			double cy = (p[0][1] + p[1][1] + p[2][1] + p[3][1]) / 4.0;
			double cz = (p[0][2] + p[1][2] + p[2][2] + p[3][2]) / 4.0;

			// 背面剔除：法线朝外，相机看不到背面
			if (nx * (clct[0] - cx) + ny * (clct[1] - cy) + nz * (clct[2] - cz) <= 0.0)
				continue;

			// 转到相机空间
			double q[4][3];
			for (int v = 0; v < 4; v++)
				worldToView(p[v][0], p[v][1], p[v][2], &q[v][0], &q[v][1], &q[v][2]);

			// 近平面裁剪（Sutherland–Hodgman，只裁 z >= NEAR_Z 一个面）
			double c[8][3];
			int n = 0;
			for (int v = 0; v < 4; v++)
			{
				int a = v;
				int b = (v + 1) % 4;
				int ina = q[a][2] >= NEAR_Z;
				int inb = q[b][2] >= NEAR_Z;

				if (ina)
				{
					for (int k = 0; k < 3; k++)
						c[n][k] = q[a][k];
					n++;
				}
				if (ina != inb)
				{
					double t = (NEAR_Z - q[a][2]) / (q[b][2] - q[a][2]);
					for (int k = 0; k < 3; k++)
						c[n][k] = q[a][k] + (q[b][k] - q[a][k]) * t;
					n++;
				}
			}
			if (n < 3)
				continue;

			// 投影
			POINT pts[8];
			double depth = 0.0;
			int ok = 1;
			int allLeft = 1, allRight = 1, allTop = 1, allBottom = 1;

			for (int v = 0; v < n; v++)
			{
				if (c[v][2] < NEAR_Z)
				{
					ok = 0;
					break;
				}
				pts[v].x = (LONG)(SCREEN_W / 2.0 + FOCAL * c[v][0] / c[v][2]);
				pts[v].y = (LONG)(SCREEN_H / 2.0 - FOCAL * c[v][1] / c[v][2]);
				depth += c[v][2];

				if (pts[v].x >= 0)      allLeft = 0;
				if (pts[v].x <= SCREEN_W) allRight = 0;
				if (pts[v].y >= 0)      allTop = 0;
				if (pts[v].y <= SCREEN_H) allBottom = 0;
			}
			if (!ok || allLeft || allRight || allTop || allBottom)
				continue;

			FaceDraw* fd = &fds[count];
			fd->n = n;
			fd->depth = depth / n;
			fd->color = faceColor(i, nx, ny, nz, fd->depth);
			memcpy(fd->pts, pts, n * sizeof(POINT));
			count++;
		}
	}

	// 画家算法：远的先画，近的后画（块之间没有互相穿插，按面中心排序足够）
	for (int i = 1; i < count; i++)
	{
		FaceDraw key = fds[i];
		int j = i - 1;
		while (j >= 0 && fds[j].depth < key.depth)
		{
			fds[j + 1] = fds[j];
			j--;
		}
		fds[j + 1] = key;
	}

	for (int i = 0; i < count; i++)
	{
		setfillcolor(fds[i].color);
		fillpolygon(fds[i].pts, fds[i].n);
	}
}
