#include "game.h"

/*
 * 键盘
 * 返回值沿用原版的数字编码：
 *   13/14/23/24 斜向，10/20 前后，3/4 左右，66 换弹，33 ESC。
 * 这样 location() 里的 switch 几乎不用改，读代码时还能对得上大一那版。
 */

int kmove(void)
{
	int w = GetKeyState('W') < 0;
	int s = GetKeyState('S') < 0;
	int a = GetKeyState('A') < 0;
	int d = GetKeyState('D') < 0;

	if (w && a) return 13;      // 左上
	if (w && d) return 14;      // 右上
	if (s && a) return 23;      // 左下
	if (s && d) return 24;      // 右下
	if (w)      return 10;      // 上
	if (s)      return 20;      // 下
	if (a)      return 3;       // 左
	if (d)      return 4;       // 右

	if (GetKeyState('R') < 0)
		return 66;              // 装弹
	if (GetKeyState(VK_ESCAPE) < 0)
		return 33;              // 退出本局

	return 0;
}
