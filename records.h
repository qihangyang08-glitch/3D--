#ifndef RECORDS_H
#define RECORDS_H

// 历史记录：限时 100 秒，每局结束把得分写入本地文件。
#define RECORD_MAX 10

struct ScoreRecord
{
	int score;
	int year, month, day, hour, minute;
};

// 读取并按分数从高到低排序，最多返回 max 条
int LoadRecords(ScoreRecord out[], int max);

// 追加一局成绩（0 分不记录），保留前 RECORD_MAX 条
void AddRecord(int score);

#endif
