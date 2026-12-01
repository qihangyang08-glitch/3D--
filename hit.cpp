#include "game.h"

/*
 * 命中判定
 *
 * 原版 hit() 的做法是：遍历 6 个靶子，算“靶子到玩家”的平面距离，
 * 只要 d <= 30 就扣血——也就是说，一枪会同时打中准星附近的全部靶子，
 * 而且完全不看准星到底指着谁。
 *
 * 现在改成真正的射线检测：
 *   从眼睛沿准星方向发射一条射线，和靶子球体求交，取最近的一个；
 *   如果射线先撞到墙，就不算命中。
 */

// 射线与 AABB 求交（slab 法），返回进入距离；-1 表示不相交
static double rayBox(const double o[3], const double d[3], const Box* b, double maxT)
{
	double lo[3] = { (double)b->x1, 0.0, (double)b->z1 };
	double hi[3] = { (double)b->x2, (double)b->h, (double)b->z2 };
	double tmin = 0.0, tmax = maxT;

	for (int a = 0; a < 3; a++)
	{
		if (fabs(d[a]) < 1e-9)
		{
			if (o[a] < lo[a] || o[a] > hi[a])
				return -1.0;
		}
		else
		{
			double t1 = (lo[a] - o[a]) / d[a];
			double t2 = (hi[a] - o[a]) / d[a];
			if (t1 > t2)
			{
				double tt = t1;
				t1 = t2;
				t2 = tt;
			}
			if (t1 > tmin) tmin = t1;
			if (t2 < tmax) tmax = t2;
			if (tmin > tmax)
				return -1.0;
		}
	}
	return tmin;
}

// 沿射线找最近的墙，返回距离；没有墙则返回 -1
double wallDistance(const double o[3], const double d[3], double maxT)
{
	double best = maxT;
	int found = 0;

	for (int i = 0; i < MAP_N; i++)
	{
		double t = rayBox(o, d, &g_map[i], best);
		if (t > 0.001 && t < best)
		{
			best = t;
			found = 1;
		}
	}
	return found ? best : -1.0;
}

int hit(Enemy enemy[], short* G)
{
	double dir[3];
	viewDir(&dir[0], &dir[1], &dir[2]);

	double cam[3] = { clct[0], clct[1], clct[2] };
	double bestT = 1e18;
	int best = -1;

	for (int i = 0; i < 6; i++)
	{
		double ox = cam[0] - enemy[i].lct[0];
		double oy = cam[1] - enemy[i].lct[1];
		double oz = cam[2] - enemy[i].lct[2];

		double b = ox * dir[0] + oy * dir[1] + oz * dir[2];
		double dist2 = ox * ox + oy * oy + oz * oz;
		double R = 30.0;                    // 靶子半径，和 draw() 里一致
		double disc = b * b - dist2 + R * R;

		if (disc < 0.0)
			continue;

		double t = -b - sqrt(disc);         // 取近端交点
		if (t <= 0.0)
			continue;

		// 墙在靶子前面 -> 被挡住
		double tw = wallDistance(cam, dir, t);
		if (tw > 0.0 && tw < t)
			continue;

		if (t < bestT)
		{
			bestT = t;
			best = i;
		}
	}

	if (best < 0)
		return 0;

	Enemy* e = &enemy[best];
	double ox = cam[0] - e->lct[0];
	double oy = cam[1] - e->lct[1];
	double oz = cam[2] - e->lct[2];
	double b = ox * dir[0] + oy * dir[1] + oz * dir[2];
	double dist2 = ox * ox + oy * oy + oz * oz;

	// 准星到靶心的垂直距离：越靠近中心伤害越高
	double offset = dist2 - b * b;
	if (offset < 0.0) offset = 0.0;
	offset = sqrt(offset);

	int base = (offset < 8.0) ? 4 : 1;      // 靶心 4 倍伤害
	int dmg = (int)(base * demagex + 0.5);
	if (dmg < 1) dmg = 1;

	e->life -= dmg;
	e->flash = gameNow() + 90;
	g_hitUntil = gameNow() + 120;

	if (e->life <= 0)
	{
		// 绿 3 分 / 金 4 分 / 红 5 分；红靶打掉后回到绿靶
		*G += 3 + (1 - e->avi);
		e->avi -= 1;
		if (e->avi < -1)
			e->avi = 1;
		e->life = 4;
	}

	return 1;
}
