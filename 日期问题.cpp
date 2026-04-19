#include <iostream>
#include <cstdio>
#include <algorithm>
#include <vector>
#include <set>

using namespace std;

// 每个月的天数，下标从1开始
int days[13] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

// 判断是否是合法日期
bool check(int y, int m, int d) {
    if (m < 1 || m > 12) return false;
    if (d < 1) return false;
    
    // 处理闰年
    int max_day = days[m];
    if (m == 2) {
        if ((y % 4 == 0 && y % 100 != 0) || (y % 400 == 0)) max_day = 29;
    }
    
    return d <= max_day;
}

int main() {
    int a, b, c;
    scanf("%d/%d/%d", &a, &b, &c);

    set<string> results; // 使用 set 自动去重并按字典序排序

    // 穷举三种拼接方式：(年, 月, 日)
    int cases[3][3] = {
        {a, b, c}, // 年/月/日
        {c, a, b}, // 月/日/年
        {c, b, a}  // 日/月/年
    };

    for (int i = 0; i < 3; i++) {
        int year = cases[i][0];
        int month = cases[i][1];
        int day = cases[i][2];

        // 补全年份
        if (year >= 60) year += 1900;
        else year += 2000;

        if (check(year, month, day)) {
            char buf[20];
            sprintf(buf, "%04d-%02d-%02d", year, month, day);
            results.insert(string(buf));
        }
    }

    // 输出结果
    for (auto res : results) {
        cout << res << endl;
    }

    return 0;
}