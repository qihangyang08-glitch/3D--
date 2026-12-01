#ifndef GAME_H
#define GAME_H

/*
 * 3D 狂暴牢八 —— 公共定义
 *
 * 和大一原版相比，这里只做了一件“结构性”的事：
 * 把世界坐标、相机状态、靶子、地图块集中定义一次。
 * 原版每个 .cpp 都重新写一遍 struct Enemy，改一个字段就要改五个文件；
 * 现在所有模块共用这一份声明。
 */

#define NOMINMAX
#ifndef _WIN32_WINNT
#define _WIN32_WINNT 0x0601
#endif

#include <windows.h>
#include <tchar.h>
#include <graphics.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

#define SCREEN_W 1000
#define SCREEN_H 800
#define FOCAL    500.0          // 焦距：和原版 500 的投影系数保持一致
#define NEAR_Z   6.0            // 近平面，避免除以 0
#define PI       3.14159265
#define EYE_H    100.0          // 玩家眼高
#define PLAYER_R 12.0           // 玩家碰撞半径（原注释里写的 10，稍微留点余量）
#define GAME_SECONDS 100
#define RELOAD_MS    1500
#define MAG_SIZE     15

// 场地范围（含外墙）
#define WORLD_MIN_X (-250)
#define WORLD_MAX_X 2750
#define WORLD_MIN_Z (-250)
#define WORLD_MAX_Z 2500

// 靶子：世界坐标 + 血量 + 颜色等级（1 绿 / 0 金 / -1 红）
struct Enemy
{
	int life;
	double lct[3];
	int avi;
	DWORD flash;                // 命中闪白的结束时间
};

// 地图块：xoz 平面上的矩形，从 y=0 长到 y=h
struct Box
{
	int x1, z1, x2, z2, h;
};

#define MAP_N  14
#define FACE_N 5
#define VERT_N 4

extern const Box g_map[MAP_N];
extern int g_wlocation[MAP_N][FACE_N][VERT_N][3];

// 全局游戏状态
extern double clct[3];          // 玩家世界坐标（x, y, z），y 恒为眼高
extern double Ang[2];           // Ang[0] 水平角 yaw，Ang[1] 俯仰角 pitch（角度制）
extern int sv;                  // 移动速度
extern float sw;                // 鼠标灵敏度（数值越大越慢）
extern float demagex;           // 伤害倍率
extern int bullet;              // 剩余子弹
extern DWORD g_flashUntil;      // 枪口火光结束时间
extern DWORD g_hitUntil;        // 命中标记结束时间

// 地图 / 靶子
void SetMap(void);
void ResetEnemies(Enemy enemy[]);

// 相机
void angle(double dx, double dy);
void worldToView(double x, double y, double z, double* vx, double* vy, double* vz);
int  projectPoint(double x, double y, double z, int* sx, int* sy);
void viewDir(double* dx, double* dy, double* dz);

// 渲染
void imageN(void);
void draw(Enemy enemy);

// 玩法
int  location(short keyb, double dt);
int  kmove(void);
int  hit(Enemy enemy[], short* G);
double wallDistance(const double o[3], const double d[3], double maxT);

// 界面
int  init(int lastscore);
int  set(void);
void stui(int keyb, int goal, int tm, int reloading);
void minimap(Enemy enemy[]);
void mouseShow(int show);
void mousePos(int* x, int* y);

// 杂项
DWORD gameNow(void);
int   AssetPath(const TCHAR* name, TCHAR* out, int cap);

#endif
