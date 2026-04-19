#include <iostream>
#include <cmath>
#include <algorithm>

using namespace std;

int main() {
    int w, m, n;
    cin >> w >> m >> n;

    // 转为从 0 开始计数，方便取模和整除运算
    m--, n--;

    // 计算 m 的坐标
    int r1 = m / w;
    int c1 = m % w;
    if (r1 % 2 != 0) c1 = (w - 1) - c1; // 奇数行翻转列号

    // 计算 n 的坐标
    int r2 = n / w;
    int c2 = n % w;
    if (r2 % 2 != 0) c2 = (w - 1) - c2; // 奇数行翻转列号

    // 计算曼哈顿距离
    int distance = abs(r1 - r2) + abs(c1 - c2);

    cout << distance << endl;

    return 0;
}