#include "game.h"

/*
 * 相机
 *
 * 原版把“视角”直接烤进世界顶点：鼠标一动，就遍历 cl[10][5][4][3] 做一次
 * int 矩阵旋转。每帧的浮点结果都被截断成整数，玩几分钟世界就歪了，
 * 小地图自然也对不上；更致命的是，没有独立的俯仰轴，所以做不出上下看。
 *
 * 现在世界坐标永远不动，每帧只根据 yaw / pitch 把“点”变换到相机空间。
 * 误差不会累积，pitch 也就顺理成章地出现了。
 */

void worldToView(double x, double y, double z, double* vx, double* vy, double* vz)
{
	double yaw = Ang[0] * PI / 180.0;
	double pitch = Ang[1] * PI / 180.0;
	double cy = cos(yaw), sy = sin(yaw);
	double cp = cos(pitch), sp = sin(pitch);

	// 先平移到以玩家为原点
	double dx = x - clct[0];
	double dy = y - clct[1];
	double dz = z - clct[2];

	// 绕 y 轴旋转（yaw）
	double tx = dx * cy - dz * sy;
	double tz = dx * sy + dz * cy;

	// 再绕相机 x 轴旋转（pitch）：抬头时，正前方的点会落到屏幕下方
	*vx = tx;
	*vy = dy * cp - tz * sp;
	*vz = dy * sp + tz * cp;
}

int projectPoint(double x, double y, double z, int* sx, int* sy)
{
	double vx, vy, vz;
	worldToView(x, y, z, &vx, &vy, &vz);
	if (vz < NEAR_Z)
		return 0;

	*sx = (int)(SCREEN_W / 2.0 + FOCAL * vx / vz);
	*sy = (int)(SCREEN_H / 2.0 - FOCAL * vy / vz);
	return 1;
}

void viewDir(double* dx, double* dy, double* dz)
{
	double yaw = Ang[0] * PI / 180.0;
	double pitch = Ang[1] * PI / 180.0;
	double cp = cos(pitch);

	*dx = sin(yaw) * cp;
	*dy = sin(pitch);
	*dz = cos(yaw) * cp;
}

void angle(double dx, double dy)
{
	// sw 越大越不灵敏，保持原版“灵敏度”滑条的方向
	double k = 0.9 / (sw > 0.01f ? sw : 0.01f);

	Ang[0] += dx * k;
	Ang[1] -= dy * k;           // 鼠标向下 -> 低头

	// 俯仰限制在 ±75°，避免翻转
	if (Ang[1] > 75.0)  Ang[1] = 75.0;
	if (Ang[1] < -75.0) Ang[1] = -75.0;

	// yaw 归一到 [0, 360)，避免数值无限增长
	while (Ang[0] >= 360.0) Ang[0] -= 360.0;
	while (Ang[0] < 0.0)    Ang[0] += 360.0;
}
