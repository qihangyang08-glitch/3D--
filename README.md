# 3D 狂暴牢八

> 大一时的第一个交互程序：用 C++ 和 EasyX 写的第一人称射击小游戏。
> 2024 年夏天开始，2026 年毕业前做一次整理，把当年没做完的东西补上。

**直接下载安装包：** [3D狂暴牢八_Setup_v1.2.exe](release/3D狂暴牢八_Setup_v1.2.exe)（约 3.3 MB）
安装包已静态链接 EasyX 和 MinGW，**不需要安装 Visual Studio、EasyX 或 VC++ 运行库**。

![开始界面](docs/screenshot-menu.png)

![游戏画面](docs/screenshot-game.png)

这是一个很小的“打靶场”：玩家在一个由方块组成的场地里移动，用鼠标转动视角，
左键射击四周的靶子，100 秒内尽可能拿高分。没有贴图、没有光照、没有物理引擎，
所有场景画面都是 EasyX 的多边形和圆。

---

## 先回答：必须装 VS 吗？

**运行：不需要。** 安装包是静态链接的，普通 Windows 10/11 x64 自带系统运行库即可。

**编译：需要编译器，但不一定要 Visual Studio。**

- Windows 自带的 `msvcrt.dll` / `ucrtbase.dll` 只是“运行库”，负责让程序跑起来，不包含编译器；
- 编译可以用 **MSVC**（Visual Studio 或 Build Tools），也可以用 **MinGW-w64**；
- 本仓库现在自带 **EasyX4MinGW**（EasyX 官方 MinGW 适配库）和 `build_mingw.ps1`，
  装一个便携的 WinLibs 就能编译，**不需要管理员权限，也不需要 VS**；
- 原来的 VS2022 工程仍然保留，想用 VS 也可以。

EasyX4MinGW 只支持 **MSVCRT** 版本的 MinGW，所以下面的 WinLibs 命令用的是 MSVCRT 版。

---

## 界面与规则

- **恢复原版白色界面**：菜单、设置页和游戏背景都改回白色；
  菜单沿用原版的青/蓝/灰三个色块按钮，封面放在右侧；
- **100 秒限时计分**：时间到或按 ESC 结束本局，按击中的靶子计分；
- **首页历史记录**：每局得分（大于 0）会保存到
  `%LOCALAPPDATA%\3D狂暴牢八\records.txt`，首页显示分数最高的 5 局；
- 历史记录按“分数从高到低、同分按日期从新到旧”排序，第一条用橙色标出；
- 卸载游戏不会删除这份记录文件。

![设置页](docs/screenshot-settings.png)

---

## 操作

| 按键 | 功能 |
| --- | --- |
| `W` `A` `S` `D` | 相对当前视角移动（斜向不会加速） |
| 鼠标移动 | 水平转头 + 上下俯仰（俯仰限制 ±75°） |
| 鼠标左键 | 射击 |
| `R` | 换弹（1.5 秒） |
| `ESC` | 结束本局，返回菜单 |

靶子分三档：绿靶 3 分、金靶 4 分、红靶 5 分。打掉一档后会升级到下一档，
红靶打掉后回到绿靶。命中靶心造成 4 倍伤害，擦边造成 1 倍伤害。

---

## 这次整理做了什么

### 1. 把“世界”从相机里拿出来，小地图不再漂

原版最核心的问题不是绘图，而是数据结构：

```cpp
// 旧版 angle.cpp：鼠标一动，就把整个世界顶点做一次 int 矩阵旋转
cl[i][j][k][0] = a[0];   // double 结果被截断成 int
cl[i][j][k][1] = a[1];
cl[i][j][k][2] = a[2];
```

每帧都截断一次，误差会一直累积；再叠加平移，玩几分钟后世界就会慢慢变形，
小地图自然对不上。更麻烦的是，视角被“烤”进了世界坐标里，想再加一个俯仰轴
几乎无处下手。

现在世界坐标是只读的：

- `g_map[14]` 保存地图块，`g_wlocation` 只在启动时生成一次顶点；
- `clct[3]` 是玩家世界坐标，用 `double`，移动时只改它；
- 每帧由 `worldToView()` 根据 `yaw / pitch` 把点变换到相机空间，不写回世界；
- 小地图直接读 `g_map`、`clct`、`Ang`，只做一次线性缩放 —— 它和主视角共享同一份绝对坐标。

这样既消除了累积误差，也让“上下看”变成一件自然的事。

### 2. 真正的俯仰视角

旧版只有绕 Y 轴的旋转，`angle()` 里甚至留着一段被注释掉的 X 轴矩阵草稿，
但因为没有独立的相机状态，做不出来。

现在相机有 `Ang[0]`（yaw）和 `Ang[1]`（pitch）：

```cpp
// 先 yaw，再 pitch；世界坐标始终不动
double tx = dx * cy - dz * sy;
double tz = dx * sy + dz * cy;
*vy = dy * cp - tz * sp;
*vz = dy * sp + tz * cp;
```

配合新的近平面裁剪，抬头低头时不会出现“墙翻到身后”的鬼影。
鼠标每帧锁回窗口中心，转头也不再受窗口边界限制。

### 3. 计算误差、判定和计时

| 旧版 | 问题 | 现在 |
| --- | --- | --- |
| `clock()` | 这是进程占用的 CPU 时间，不是墙上时间，计时会飘 | `GetTickCount()` |
| `d = sqrt(x*x + z*z)` 后投影 | 只用平面距离，不是真深度 | 相机空间 `z` 做透视除法 |
| 斜向移动 x、z 各加一份 `sv` | 斜着走快 41% | 斜向乘 `0.7071` 归一化 |
| 用“面的对角线”判碰撞 | 一根斜线代表整面墙 | 圆 vs AABB，分轴滑动 |
| 一枪遍历所有靶子，`d <= 30` 就扣血 | 一枪打中全部附近靶子 | 准星射线 + 球体求交 + 墙体遮挡，只打最近一个 |
| 换弹时每帧重置 `start1` | 按住 R 永远换不完 | 记录 `reloadEnd`，只启动一次 |
| 所有面按数组顺序画 | 近墙被远墙盖住 | 背面剔除 + 近平面裁剪 + 按深度从远到近排序 |
| 固定 `fps = 20` 的 `clock()` 节流 | 帧率不稳，移动速度跟帧率绑定 | `GetTickCount()` + `dt`，移动按时间积分 |

另外补上了：

- **小地图**：地图块、靶子、玩家朝向、视野锥，全部来自世界坐标；
  （旧目录里还留着一个 `ump.cpp` 的小地图草稿，打开只有一行网盘链接；这次是按世界坐标重新写的。）
- **首页历史记录**：Top 5 保存在 `%LOCALAPPDATA%\3D狂暴牢八\records.txt`，启动时读取，结算时写入；
- **白色界面**：菜单/设置/游戏恢复白底，菜单沿用原版青、蓝、灰三个按钮；
- **外墙**：原来场地四周是敞开的，现在补了 4 面墙，小地图和碰撞都完整了；
- **地面网格**：给俯仰一个参照，不然抬头低头只有空白；
- **HUD**：子弹、得分、时间、WASD 按键指示、命中标记、换弹提示；
- **菜单/设置**：鼠标悬停、当前值显示、可用的返回按钮；
- **结算画面**：时间到或 ESC 后显示本局得分；
- **图标**：使用旧目录里找到的 `icon.ico`；
- **封面**：旧代码里写死的 `F:\作业\3D\...jpg` 已经失效，从旧目录找回了原图，改名为 `cover.jpg`；
- **资源路径**：不再写死绝对路径，按 exe 目录、上级目录、工作目录依次查找。

---

## 保留了哪些“大一的味道”

这次没有换引擎，也没有把项目改写成“现代 C++ 图形框架”。仍然是：

- 一个 `.cpp` 一个职责，文件名和函数名尽量沿用：`imageN`、`angle`、`location`、`hit`、`stui`、`draw`、`kmove`、`set`；
- `kmove()` 仍然返回 `10/20/3/4/13/14/23/24/66/33` 这些数字编码，`location()` 里还是那个 `switch`；
- HUD 里那把多边形手枪、设置页的 YANAMI / YAKISHIO / KOMARI 头像、最后 5 秒的“Come On!!!”和牢八贴图都还在；
- 中文注释、C 风格的数组和循环、EasyX 的 `fillpolygon` / `fillcircle`；
- 依赖仍然是 **EasyX + Winmm**，没有引入 SDL/OpenGL。

变的只是底层那层“世界坐标 -> 相机 -> 屏幕”的数据流，以及当年没写完的功能。

---

## 目录

```text
3D狂暴牢八/
├─ 3D狂暴牢八.sln          Visual Studio 2022 解决方案（可选）
├─ 3D.vcxproj              MSVC 工程配置
├─ build_mingw.ps1/.bat    MinGW 一键构建（不需要 VS）
├─ mingw_main.cpp          MinGW 的 WinMain 入口
├─ 3D_mingw.rc             MinGW 图标资源
├─ game.h                  公共类型、常量、全局状态、函数声明
├─ main.cpp                主循环、输入、音乐、结算
├─ SetMap.cpp              地图数据 + 世界顶点缓存 + 靶子复位
├─ angle.cpp               相机：yaw/pitch、世界->相机、投影
├─ imageN.cpp              渲染：地面、背面剔除、近平面裁剪、画家排序
├─ location.cpp            移动 + AABB 碰撞
├─ keyboard.cpp            WASD / R / ESC
├─ hit.cpp                 准星射线、球体求交、墙体遮挡、计分
├─ ui.cpp                  HUD + 小地图
├─ records.cpp/h           历史记录读写（Top 5）
├─ init.cpp                开始菜单
├─ setting.cpp             设置界面
├─ cover.jpg               从旧目录找回的封面
├─ icon.ico                从旧目录找回的图标
├─ 牢八.png / 老八.mp3      原来的素材
├─ KOMARI.jpg / YANAMI.jpg / YAKISHIO.jpg
├─ third_party/easyx4mingw EasyX 官方 MinGW 库（约 600 KB）
├─ installer/              Inno Setup 安装包脚本 + 中文语言文件
├─ release/                生成的安装包
└─ docs/                   场地俯视图 + 实际运行截图
```

---

## 运行与构建

### 方式 A：直接安装（普通玩家）

双击 [release/3D狂暴牢八_Setup_v1.2.exe](release/3D狂暴牢八_Setup_v1.2.exe)。

- 默认安装到 `%LOCALAPPDATA%\Programs\3D狂暴牢八`；
- 不需要管理员权限；
- 自带开始菜单快捷方式，桌面快捷方式可选；
- 自带卸载程序；
- 游戏 exe 静态链接，只依赖 Windows 系统 DLL。

安装包没有代码签名，Windows SmartScreen 可能提示“未知发布者”；选择“更多信息 → 仍要运行”即可。

安装包 SHA-256 校验值见 [release/SHA256SUMS.txt](release/SHA256SUMS.txt)。

### 方式 B：MinGW 构建（不需要 VS）

```powershell
winget install BrechtSanders.WinLibs.POSIX.MSVCRT.LLVM
cd 3D狂暴牢八
.\build_mingw.bat
```

或者：

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File .\build_mingw.ps1
```

- 脚本会自动在 PATH 和 WinGet 安装目录里找 `g++`；
- 如果 MinGW 在别处：`.\build_mingw.ps1 -MinGW "D:\mingw64"`；
- 输出：`bin\mingw-x64\Release\3D.exe`，素材会自动复制到同目录；
- 链接 EasyX 使用的是仓库内的 `third_party/easyx4mingw/lib64/libeasyxw.a`；
- `-static` 静态链接，生成的 exe 不再需要 MinGW DLL。

> EasyX4MinGW 要求 MSVCRT 版 MinGW；不要用 UCRT 版或 MSYS2 的 UCRT 环境。

### 方式 C：Visual Studio（可选）

1. 安装 Visual Studio 2022（v143）；
2. 安装 [EasyX 2024](https://easyx.cn)；
3. 打开 `3D狂暴牢八.sln`，选择 x64，按 F5。

VS 工程仍使用本机安装的 EasyX，不把 MSVC 二进制库塞进仓库。

### 重新生成安装包

```powershell
cd installer
& "C:\Program Files (x86)\Inno Setup 6\ISCC.exe" "3D狂暴牢八.iss"
```

输出在 `release\`。脚本使用 `PrivilegesRequired=lowest`，安装到当前用户目录。

---

## 验证情况

已在 Windows 11（2560×1440）上实际完成：

- WinLibs GCC 16.2.0（MSVCRT）+ EasyX4MinGW 25.9.10 编译通过；
- Release exe 启动、白色菜单、历史记录、开始游戏、小地图、HUD 均正常；
- Inno Setup 6.7.3 生成安装包；
- 静默安装到测试目录后，安装版 exe 能正常加载封面并启动。

截图就是实际运行画面，不是手绘或模拟图。

---

## 已知限制

- EasyX 只支持 Windows + MSVC/MinGW，不是跨平台项目；
- 没有纹理、光照、阴影，块面颜色只是简单的方向光 + 距离雾；
- 遮挡使用“面中心排序”的画家算法，不是逐像素 Z-buffer，极端角度下两个大面可能有排序瑕疵；
- 靶子是 billboard 圆，不是真 3D 模型；
- 音频用 MCI 播放 `老八.mp3`，个别系统对中文长路径支持不好时会静默失败，不影响游戏；
- 安装包未做代码签名。

---

## 素材说明

`cover.jpg`、`牢八.png`、`老八.mp3`、三张角色头像均来自当年的个人素材，仅用于学习/纪念，
角色和梗的版权归原作者所有，请勿商用。

EasyX4MinGW 的版权归 EasyX 作者所有，来源和版本记录在
`third_party/easyx4mingw/SOURCE.txt`。
