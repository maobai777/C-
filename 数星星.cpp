#include <iostream>

using namespace std;

const int MAX_X = 32010; // x坐标的最大范围
int tr[MAX_X];           // 树状数组，维护每个x坐标出现的次数
int level[15005];        // 记录每个等级的星星数量
int n;

int lowbit(int x) {
    return x & -x;
}

// 在x坐标处增加一颗星星
void add(int x, int v) {
    for (int i = x; i < MAX_X; i += lowbit(i)) tr[i] += v;
}

// 查询x坐标左边（包含x）共有多少颗星星
int query(int x) {
    int res = 0;
    for (int i = x; i > 0; i -= lowbit(i)) res += tr[i];
    return res;
}

int main() {
    // 优化输入
    ios::sync_with_stdio(false);
    cin.tie(0);

    cin >> n;
    for (int i = 0; i < n; i++) {
        int x, y;
        cin >> x >> y;
        x++; // 坐标从0开始，树状数组下标从1开始，所以整体右移

        // 1. 先查询：当前有多少颗星星的 x' <= x
        // 因为y是按顺序给出的，所以现在tr里存的星星y都 <= 当前星星的y
        int k = query(x); 
        level[k]++; // 这颗星星就是 k 级的

        // 2. 再更新：把这颗星星插入树状数组
        add(x, 1);
    }

    // 输出每个等级的数量
    for (int i = 0; i < n; i++) {
        cout << level[i] << "\n";
    }

    return 0;
}