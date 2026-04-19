#include <iostream>
#include <algorithm>
#include <vector>

using namespace std;

const int MAXN = 100005;

struct Log {
    int ts, id;
};

// 按时间从小到大排序
bool compareLog(const Log& a, const Log& b) {
    return a.ts < b.ts;
}

int cnt[MAXN];      // 记录当前窗口内每个id获得的赞数
bool is_hot[MAXN];  // 标记是否为热帖
Log logs[MAXN];

int main() {
    int n, d, k;
    if (!(cin >> n >> d >> k)) return 0;

    for (int i = 0; i < n; i++) {
        cin >> logs[i].ts >> logs[i].id;
    }

    // 1. 排序：这是滑动窗口的前提
    sort(logs, logs + n, compareLog);

    // 2. 双指针滑动窗口
    for (int i = 0, j = 0; i < n; i++) {
        int id = logs[i].id;
        cnt[id]++; // 当前帖子赞数加1

        // 如果当前跨度超过或等于 D，说明左边的日志失效了，需要移出窗口
        // 注意区间是 [T, T+D)，所以差值 >= D 时就要右移 j
        while (logs[i].ts - logs[j].ts >= d) {
            cnt[logs[j].id]--;
            j++;
        }

        // 3. 检查是否达到热帖标准
        if (cnt[id] >= k) {
            is_hot[id] = true;
        }
    }

    // 4. 按从小到大输出结果
    for (int i = 0; i < MAXN; i++) {
        if (is_hot[i]) {
            cout << i << endl;
        }
    }

    return 0;
}