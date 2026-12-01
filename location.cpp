#include "game.h"

/*
 * 移动与碰撞
 *
 * 原版的 judge() 取每个面的“顶点 0 -> 顶点 3”对角线，算玩家到这条线的距离，
 * 本质上是在用一根斜线代表整面墙；而且斜向移动时 x、z 各加一份速度，实际快了 41%。
 * 这里改成：
 *   - 玩家是一个半径 PLAYER_R 的圆，和地图块的 AABB 做碰撞；
 *   - x、z 分轴移动，撞墙时还能沿着墙滑；
 *   - 斜向速度归一化；
 *   - WASD 相对当前视角，而不是相对世界坐标轴。
 */

static int judge(double x, double z)
{
	// 场地外框（外墙已经包含在 g_map 里，这里再兜一层底）
	if (x < WORLD_MIN_X + PLAYER_R || x > WORLD_MAX_X - PLAYER_R ||
		z < WORLD_MIN_Z + PLAYER_R || z > WORLD_MAX_Z - PLAYER_R)
		return 0;

	for (int i = 0; i < MAP_N; i++)
	{
		const Box* b = &g_map[i];
		if (x > b->x1 - PLAYER_R && x < b->x2 + PLAYER_R &&
			z > b->z1 - PLAYER_R && z < b->z2 + PLAYER_R)
			return 0;
	}
	return 1;
}

int location(short keyb, double dt)
{
	double f = 0, s = 0;        // f: 前后，s: 左右

	// keyb 的编码沿用原版，方便对照
	switch (keyb)
	{
	case 13: f = 1;  s = -1; break;     // W + A
	case 14: f = 1;  s = 1;  break;     // W + D
	case 23: f = -1; s = -1; break;     // S + A
	case 24: f = -1; s = 1;  break;     // S + D
	case 10: f = 1;          break;     // W
	case 20: f = -1;         break;     // S
	case 3:  s = -1;         break;     // A
	case 4:  s = 1;          break;     // D
	}

	if (f != 0 && s != 0)
	{
		f *= 0.70710678;                // 斜向不加速
		s *= 0.70710678;
	}

	if (f != 0 || s != 0)
	{
		double yaw = Ang[0] * PI / 180.0;
		double step = sv * 50.0 * dt;   // 原版是每帧 sv（约 50FPS），换算成按时间

		// 前方向量 (sin, cos)，右方向量 (cos, -sin)
		double dx = (sin(yaw) * f + cos(yaw) * s) * step;
		double dz = (cos(yaw) * f - sin(yaw) * s) * step;

		double nx = clct[0] + dx;
		if (judge(nx, clct[2]))
			clct[0] = nx;

		double nz = clct[2] + dz;
		if (judge(clct[0], nz))
			clct[2] = nz;
	}

	if (keyb == 66)
		return 66;

	return 0;
}
