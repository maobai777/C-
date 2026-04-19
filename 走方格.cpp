#include <iostream>

using namespace std;

long long f[35][35]; 

int main() {
    int n, m;
    cin >> n >> m;

    // 如果起点或终点本身就是偶数行偶数列，直接输出0（虽然题目一般保证起点合法）
    if (n % 2 == 0 && m % 2 == 0) {
        cout << 0 << endl;
        return 0;
    }

    f[1][1] = 1;

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            // 跳过起点，因为它已经初始化了
            if (i == 1 && j == 1) continue;

            // 核心限制：行号和列号不能同时为偶数
            if (i % 2 == 0 && j % 2 == 0) {
                f[i][j] = 0;
            } else {
                // 当前格子的方案数 = 上方格子的方案数 + 左方格子的方案数
                f[i][j] = f[i - 1][j] + f[i][j - 1];
            }
        }
    }

    cout << f[n][m] << endl;

    return 0;
}