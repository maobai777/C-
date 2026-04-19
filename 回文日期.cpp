#include <iostream>
#include <cstdio>

using namespace std;

// 每个月的天数（平年）
int days[13] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

// 检查日期是否真实存在
bool check(int date) {
    int year = date / 10000;
    int month = date % 10000 / 100;
    int day = date % 100;

    if (month == 0 || month > 12) return false;
    if (day == 0) return false;

    if (month != 2) {
        if (day > days[month]) return false;
    } else {
        // 闰年判断
        int leap = (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
        if (day > 28 + leap) return false;
    }
    return true;
}

int main() {
    int date1, date2;
    cin >> date1 >> date2;

    int res = 0;
    // 只枚举前4位（年份）
    for (int i = 1000; i <= 9999; i++) {
        // 根据年份构造回文数
        // 比如 i = 2021, x = 2021, 然后拼接反转的 1202
        int date = i, temp = i;
        for (int j = 0; j < 4; j++) {
            date = date * 10 + temp % 10;
            temp /= 10;
        }

        // 判断构造出来的日期是否在范围内且合法
        if (date >= date1 && date <= date2 && check(date)) {
            res++;
        }
    }

    cout << res << endl;
    return 0;
}