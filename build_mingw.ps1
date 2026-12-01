# 3D 狂暴牢八 —— MinGW 构建脚本
#
# 用法：
#   .\build_mingw.ps1
#   .\build_mingw.ps1 -MinGW "D:\mingw64"
#   .\build_mingw.ps1 -Debug
#
# 依赖：MinGW-w64（MSVCRT 版本）+ 本仓库 third_party\easyx4mingw
# 不需要 Visual Studio，也不需要管理员权限。

param(
	[string]$MinGW = "",
	[switch]$Debug
)

$ErrorActionPreference = "Stop"
$root = $PSScriptRoot
$config = if ($Debug) { "Debug" } else { "Release" }
$outDir = Join-Path $root "bin\mingw-x64\$config"
$objDir = Join-Path $root "obj\mingw-x64\$config"
$easyx = Join-Path $root "third_party\easyx4mingw"
$buildDir = Join-Path $env:TEMP "3D_mingw_build"

function Find-MinGW
{
	if ($MinGW) { return $MinGW }

	$g = Get-Command g++ -ErrorAction SilentlyContinue
	if ($g) { return (Split-Path (Split-Path $g.Source -Parent) -Parent) }

	$candidates = @(
		"$env:LOCALAPPDATA\Microsoft\WinGet\Packages\BrechtSanders.WinLibs.POSIX.MSVCRT.LLVM_*\mingw64",
		"C:\msys64\mingw64",
		"C:\mingw64",
		"D:\vs\mingw64"
	)

	foreach ($c in $candidates)
	{
		$found = Get-Item $c -ErrorAction SilentlyContinue | Select-Object -First 1
		if ($found) { return $found.FullName }
	}

	throw "找不到 MinGW。请安装 WinLibs，或用 -MinGW <路径> 指定 mingw64 目录。"
}

$MinGW = (Resolve-Path (Find-MinGW)).Path
$gxx = Join-Path $MinGW "bin\g++.exe"
$windres = Join-Path $MinGW "bin\windres.exe"
if (-not (Test-Path $gxx)) { throw "找不到 $gxx" }
if (-not (Test-Path $windres)) { throw "找不到 $windres" }

New-Item -ItemType Directory -Force -Path $outDir, $objDir, $buildDir | Out-Null

# windres 对中文路径支持不好，资源和中间 exe 先在 ASCII 临时目录生成
Copy-Item (Join-Path $root "3D_mingw.rc") $buildDir -Force
Copy-Item (Join-Path $root "icon.ico") $buildDir -Force
# 链接器对中文 -L 路径也不友好，库和头文件同样放进 ASCII 临时目录
$easyxBuild = Join-Path $buildDir "easyx"
New-Item -ItemType Directory -Force -Path (Join-Path $easyxBuild "include") | Out-Null
New-Item -ItemType Directory -Force -Path (Join-Path $easyxBuild "lib") | Out-Null
Copy-Item (Join-Path $easyx "include\*") (Join-Path $easyxBuild "include") -Force
Copy-Item (Join-Path $easyx "lib64\*.a") (Join-Path $easyxBuild "lib") -Force
$resObj = Join-Path $buildDir "3D.res.o"
Push-Location $buildDir
& $windres -I $buildDir "3D_mingw.rc" -O coff -o "3D.res.o"
Pop-Location
if ($LASTEXITCODE -ne 0) { throw "windres 失败" }

$sources = Get-ChildItem $root -Filter *.cpp | Sort-Object Name | ForEach-Object { $_.FullName }
if ($sources.Count -lt 5) { throw "没有找到源文件，请在项目根目录运行。" }

$exe = Join-Path $outDir "3D.exe"
$tmpExe = Join-Path $buildDir "3D.exe"
$gxxArgs = @(
	"-std=c++17",
	$(if ($Debug) { "-g" } else { "-O2" }),
	$(if ($Debug) { "-O0" } else { "-s" }),
	"-DUNICODE", "-D_UNICODE",
	"-I", (Join-Path $easyxBuild "include"),
	"-I", $root
) + $sources + @(
	$resObj,
	"-L", (Join-Path $easyxBuild "lib"),
	"-leasyxw",
	"-lwinmm", "-lgdi32", "-luser32", "-lole32", "-luuid", "-lshell32",
	"-static", "-static-libgcc", "-static-libstdc++",
	"-mwindows",
	"-o", $tmpExe
)

Write-Host "MinGW : $MinGW"
Write-Host "输出  : $exe"
& $gxx @gxxArgs
if ($LASTEXITCODE -ne 0) { throw "编译失败" }

Copy-Item $tmpExe $exe -Force

# 把运行所需素材放到 exe 旁边
$assets = @("cover.jpg", "KOMARI.jpg", "YANAMI.jpg", "YAKISHIO.jpg", "牢八.png", "老八.mp3")
foreach ($a in $assets)
{
	$src = Join-Path $root $a
	if (Test-Path $src) { Copy-Item $src $outDir -Force }
}

$size = (Get-Item $exe).Length / 1MB
Write-Host ("完成：{0:N2} MB，素材已复制到 {1}" -f $size, $outDir)
