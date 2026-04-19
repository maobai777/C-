/* 糖果店的老板一共有 M
 种口味的糖果出售。为了方便描述，我们将 M种口味编号 1∼M小明希望能品尝到所有口味的糖果。遗憾的是老板并不单独出售糖果，而是 K
颗一包整包出售。
幸好糖果包装上注明了其中 K颗糖果的口味，所以小明可以在买之前就知道每包内的糖果口味。给定 N包糖果，请你计算小明最少买几包，就可以品尝到所有口味的糖果。

输入格式
第一行包含三个整数 N,M,K
。

接下来 N
 行每行 K
 个整数 T1,T2,⋅⋅⋅,TK
，代表一包糖果的口味。

输出格式
一个整数表示答案。

如果小明无法品尝所有口味，输出 −1
。

数据范围
1≤N≤100
,
1≤M,K≤20
,
1≤Ti≤M

输入样例：
6 5 3
1 1 2
1 2 3
1 1 3
2 3 5
5 4 2
5 1 2
输出样例：
2 */

#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath> // 引入 pow 函数

using namespace std;

int main() {
    int N, M, K;
    if (!(cin >> N >> M >> K)) return 0;

    // 1. 计算总共有多少种口味组合 (2的M次方)
    // 比如 M=5，组合就有 32 种
    int total_states = 1;
    for (int i = 0; i < M; i++) total_states *= 2;

    // 2. 初始化 DP 容器
    // 用 N+1 代表“不可能达到的状态”
    vector<int> dp(total_states, N + 1);
    dp[0] = 0; // 0种口味需要0包

    for (int i = 0; i < N; i++) {
        // --- 核心修改点 1：计算这包糖果的“身份分值” ---
        int current_pkg_value = 0;
        vector<int> tastes_in_this_pkg(K);
        for (int j = 0; j < K; j++) {
            cin >> tastes_in_this_pkg[j];
        }

        // 我们用一种更土但更好懂的方法计算这包糖果对应的数字
        // 每种口味对应一个独立的分值：口味1=1, 口味2=2, 口味3=4, 口味4=8...
        for (int m = 1; m <= M; m++) {
            bool has_this_taste = false;
            for (int t : tastes_in_this_pkg) {
                if (t == m) {
                    has_this_taste = true;
                    break;
                }
            }
            if (has_this_taste) {
                // 计算 2 的 (m-1) 次方
                int value = 1;
                for (int p = 0; p < m - 1; p++) value *= 2;
                current_pkg_value += value;
            }
        }

        // --- 核心修改点 2：合并状态 ---
        // 我们从后往前更新，可以避免同一包糖果被重复计算到同一个方案里
        for (int s = total_states - 1; s >= 0; s--) {
            if (dp[s] > N) continue; // 如果当前口味组合凑不出来，跳过

            // 这里的 | 其实就是数学上的：合并两个集合
            // 为了完全不用位运算符号，我们可以写一个模拟合并
            int next_s = 0;
            int temp_s = s;
            int temp_pkg = current_pkg_value;
            int place_value = 1;

            // 逐位检查：只要 s 或者 pkg 里有这一位，next_s 这一位就是 1
            for (int m = 0; m < M; m++) {
                if ((temp_s % 2 == 1) || (temp_pkg % 2 == 1)) {
                    next_s += place_value;
                }
                temp_s /= 2;
                temp_pkg /= 2;
                place_value *= 2;
            }

            if (dp[next_s] > dp[s] + 1) {
                dp[next_s] = dp[s] + 1;
            }
        }
    }

    // 3. 输出结果
    if (dp[total_states - 1] > N) {
        cout << -1 << endl;
    } else {
        cout << dp[total_states - 1] << endl;
    }

    return 0;
}