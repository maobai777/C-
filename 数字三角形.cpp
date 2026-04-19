#include <iostream>
#include <algorithm>

using namespace std;

const int N = 510, INF = 1e9;

int n;
int w[N][N];
int f[N][N];

int main() {
    cin >> n;
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= i; j++)
            cin >> w[i][j];

    // 1. 初始化为极小值（防止负数路径被 0 覆盖）
    for (int i = 0; i <= n; i++)
        for (int j = 0; j <= i + 1; j++)
            f[i][j] = -INF;

    f[1][1] = w[1][1];

    // 2. 递推过程
    for (int i = 2; i <= n; i++) {
        for (int j = 1; j <= i; j++) {
            f[i][j] = max(f[i - 1][j - 1], f[i - 1][j]) + w[i][j];
        }
    }

    // 3. 结果在最后一行找最大值
    int res = -INF;
    for (int i = 1; i <= n; i++) res = max(res, f[n][i]);

    cout << res << endl;

    return 0;
}