#include <iostream>
#include <algorithm>

using namespace std;

const int N = 55;
const int MOD = 1000000007;

int n, m, k;
int w[N][N];
int f[N][N][13][14]; // i, j, 数量, 最大价值

int main() {
    cin >> n >> m >> k;
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            cin >> w[i][j];
            w[i][j]++; // 价值范围0-12，整体偏移1，变为1-13。0表示手里没东西。
        }
    }

    // 初始化起点
    // 情况1：拿第一个
    f[1][1][1][w[1][1]] = 1;
    // 情况2：不拿第一个
    f[1][1][0][0] = 1;

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            if (i == 1 && j == 1) continue; // 起点已初始化
            for (int cnt = 0; cnt <= k; cnt++) {
                for (int v = 0; v <= 13; v++) {
                    int &val = f[i][j][cnt][v];
                    
                    // 不取当前物品
                    val = (val + f[i - 1][j][cnt][v]) % MOD;
                    val = (val + f[i][j - 1][cnt][v]) % MOD;

                    // 取当前物品
                    if (cnt > 0 && v == w[i][j]) {
                        for (int prev_v = 0; prev_v < v; prev_v++) {
                            val = (val + f[i - 1][j][cnt - 1][prev_v]) % MOD;
                            val = (val + f[i][j - 1][cnt - 1][prev_v]) % MOD;
                        }
                    }
                }
            }
        }
    }

    // 统计结果：在终点 (n, m) 处，拿了 k 个物品，最大价值可以是 1~13 中的任意值
    long long res = 0;
    for (int i = 1; i <= 13; i++) res = (res + f[n][m][k][i]) % MOD;

    cout << res << endl;

    return 0;
}