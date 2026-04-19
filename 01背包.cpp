#include <iostream>
#include <algorithm>
#include <vector>

using namespace std;

int main() {
    int N, V;
    cin >> N >> V;

    // dp[j] 表示容量为 j 时的最大价值
    vector<int> dp(V + 1, 0);

    for (int i = 0; i < N; i++) {
        int v, w;
        cin >> v >> w;
        // 必须逆序遍历，防止同一件物品被重复计算
        for (int j = V; j >= v; j--) {
            dp[j] = max(dp[j], dp[j - v] + w);
        }
    }

    cout << dp[V] << endl;

    return 0;
}
/* 4 5
1 2
2 4
3 4
4 5 */