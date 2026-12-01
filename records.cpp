#include "game.h"
#include "records.h"

/*
 * 历史记录
 *
 * 原版首页只有一行 "Last Score"，而且每次启动都从 0 开始。
 * 现在把每局成绩写到 %LOCALAPPDATA%\3D狂暴牢八\records.txt，
 * 首页显示分数最高的 5 局，按“分数 -> 日期”排序。
 *
 * 文件格式很简单，一行一条：
 *   score year month day hour minute
 * 全部是数字，方便 _tfopen/fscanf，也方便手动查看。
 */

static int RecordPath(TCHAR* path, int cap)
{
	TCHAR base[MAX_PATH] = { 0 };
	DWORD n = GetEnvironmentVariable(_T("LOCALAPPDATA"), base, (DWORD)_countof(base));

	if (n == 0 || n >= (DWORD)_countof(base))
	{
		// 极端情况下退回 exe 目录
		GetModuleFileName(NULL, base, (DWORD)_countof(base));
		TCHAR* p = _tcsrchr(base, _T('\\'));
		if (p)
			*p = 0;
	}

	TCHAR dir[MAX_PATH];
	_stprintf_s(dir, _countof(dir), _T("%s\\3D狂暴牢八"), base);
	CreateDirectory(dir, NULL);

	_stprintf_s(path, cap, _T("%s\\records.txt"), dir);
	return 1;
}

static int Better(const ScoreRecord& a, const ScoreRecord& b)
{
	if (a.score != b.score)
		return a.score > b.score;
	if (a.year != b.year)   return a.year > b.year;
	if (a.month != b.month) return a.month > b.month;
	if (a.day != b.day)     return a.day > b.day;
	if (a.hour != b.hour)   return a.hour > b.hour;
	return a.minute > b.minute;
}

static void SortRecords(ScoreRecord list[], int n)
{
	for (int i = 1; i < n; i++)
	{
		ScoreRecord key = list[i];
		int j = i - 1;
		while (j >= 0 && Better(key, list[j]))
		{
			list[j + 1] = list[j];
			j--;
		}
		list[j + 1] = key;
	}
}

int LoadRecords(ScoreRecord out[], int max)
{
	if (!out || max <= 0)
		return 0;

	TCHAR path[MAX_PATH];
	RecordPath(path, MAX_PATH);

	FILE* fp = _tfopen(path, _T("r"));
	if (!fp)
		return 0;

	int n = 0;
	while (n < max)
	{
		ScoreRecord r;
		if (fscanf(fp, "%d %d %d %d %d %d",
			&r.score, &r.year, &r.month, &r.day, &r.hour, &r.minute) != 6)
			break;
		if (r.score < 0)
			continue;
		out[n++] = r;
	}
	fclose(fp);

	SortRecords(out, n);
	return n;
}

void AddRecord(int score)
{
	if (score <= 0)
		return;

	ScoreRecord list[RECORD_MAX + 1];
	int n = LoadRecords(list, RECORD_MAX);

	SYSTEMTIME st;
	GetLocalTime(&st);

	list[n].score = score;
	list[n].year = st.wYear;
	list[n].month = st.wMonth;
	list[n].day = st.wDay;
	list[n].hour = st.wHour;
	list[n].minute = st.wMinute;
	n++;

	SortRecords(list, n);
	if (n > RECORD_MAX)
		n = RECORD_MAX;

	TCHAR path[MAX_PATH];
	RecordPath(path, MAX_PATH);

	FILE* fp = _tfopen(path, _T("w"));
	if (!fp)
		return;

	for (int i = 0; i < n; i++)
	{
		_ftprintf(fp, _T("%d %d %d %d %d %d\n"),
			list[i].score, list[i].year, list[i].month,
			list[i].day, list[i].hour, list[i].minute);
	}
	fclose(fp);
}
