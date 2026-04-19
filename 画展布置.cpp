#include <iostream>
#include <vector>
#include <algorithm>
#include <climits> // 必须引入此头文件才能使用 LONG_LONG_MAX

using namespace std;

int main() {
    // 优化标准输入输出流速度，防止大数据量下超时
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n, m;
    // 读取画作总数 N 和需要挑选的数量 M
    if (!(cin >> n >> m)) return 0;

    // 使用 long long 防止后续计算平方时溢出
    vector<long long> a(n);
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
    }

    // 1. 将所有画作的艺术价值按从小到大排序，让选出的 M 幅画在数组中连续
    sort(a.begin(), a.end());

    // 2. 初始擂主是一个超级大数，确保第一个真实窗口的结果一定能覆盖它
    long long min_L = LONG_LONG_MAX; 

    // 3. 滑动窗口遍历：因为还没有计算过任何真实窗口，所以老老实实从下标 0 开始 0 1 2 3
    for (int i = 0; i <= n - m; ++i) {
        // 计算当前窗口的最大值平方与最小值平方的差
        long long current_L = a[i + m - 1] * a[i + m - 1] - a[i] * a[i];
        
        // 如果当前窗口的值比历史最小值还要小，就更新“擂主”
        if (current_L < min_L) {
            min_L = current_L;
        }
    }

    // 输出最终的最小 L 值
    cout << min_L << "\n";

    return 0;
}