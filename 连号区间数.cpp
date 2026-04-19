#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int n;
    // 优化输入效率
    ios::sync_with_stdio(false);
    cin.tie(0);

    cin >> n;

    vector<int> p(n + 1);
    for (int i = 1; i <= n; i++) {
        cin >> p[i];
    }

    long long count = 0; // 连号区间数量

    for (int i = 1; i <= n; i++) {
        int max_val = -1e9; // 初始化为极小值
        int min_val = 1e9;  // 初始化为极大值
        
        for (int j = i; j <= n; j++) {
            // 随着右端点延伸，动态更新区间的最大最小数
            max_val = max(max_val, p[j]);
            min_val = min(min_val, p[j]);

            // 核心判断公式：最大值 - 最小值 == 下标差
            if (max_val - min_val == j - i) {
                count++;
            }
        }
    }

    cout << count << endl;

    return 0;
}