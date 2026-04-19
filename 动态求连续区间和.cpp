#include <iostream>
#include <vector>

using namespace std;

const int MAXN = 100005;
int tr[MAXN]; // 树状数组
int n, m;

// lowbit函数：返回参数x在二进制下最低位1及其后面的0构成的数值
int lowbit(int x) {
    return x & -x;
}

// 修改操作：在第 x 个位置加上 v
// 树状数组更新时，需要向上更新所有包含该节点的父节点
void add(int x, int v) {
    for (int i = x; i <= n; i += lowbit(i)) {
        tr[i] += v;
    }
}

// 查询操作：求前 x 个数的和
// 树状数组查询时，通过不断减去 lowbit 向下累加区间和
int query(int x) {
    int res = 0;
    for (int i = x; i > 0; i -= lowbit(i)) {
        res += tr[i];
    }
    return res;
}

int main() {
    // 提高输入输出效率
    ios::sync_with_stdio(false);
    cin.tie(0);

    cin >> n >> m;

    // 初始化树状数组
    for (int i = 1; i <= n; i++) {
        int val;
        cin >> val;
        add(i, val);
    }

    while (m--) {
        int k, a, b;
        cin >> k >> a >> b;
        if (k == 0) {
            // 区间 [a, b] 的和 = 前 b 个数的和 - 前 a-1 个数的和
            cout << query(b) - query(a - 1) << "\n";
        } else {
            // 第 a 个数加上 b
            add(a, b);
        }
    }

    return 0;
}