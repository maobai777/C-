#include <iostream>
#include <algorithm>

using namespace std;

const int N = 1010;
int dp[N]; // 空间优化到一维

int main() {
    int n, v_cap;
    cin >> n >> v_cap;

    for (int i = 0; i < n; i++) {
        int v, w;
        cin >> v >> w;
        
        // 正序遍历！
        // 因为 dp[j-v] 是在本轮循环中已经更新过的，
        // 意味着它可能已经包含了第 i 种物品，这正好符合“无限件”的要求。
        for (int j = v; j <= v_cap; j++) {
            dp[j] = max(dp[j], dp[j - v] + w);
        }
    }

    cout << dp[v_cap] << endl;

    return 0;
}