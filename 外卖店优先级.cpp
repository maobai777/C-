#include <iostream>
#include <algorithm>

using namespace std;

// 定义最大范围
const int N = 100010;

// 使用 pair 替代结构体：first 存时间 ts，second 存店号 id
pair<int, int> orders[N];

int score[N]; // 记录每家店的当前优先级
int last[N];  // 记录每家店上一次收到订单的时间
bool st[N];   // 记录每家店是否在优先缓存中

int main() {
    int n, m, t;
    // 使用 scanf 提高大数量级下的读入速度
    if (scanf("%d%d%d", &n, &m, &t) != 3) return 0;

    for (int i = 0; i < m; i++) {
        scanf("%d%d", &orders[i].first, &orders[i].second);
    }

    // 1. 排序：pair 默认按 first (ts) 升序，first 相同时按 second (id) 升序
    sort(orders, orders + m);

    // 2. 遍历订单处理
    for (int i = 0; i < m; ) {
        int j = i;
        // 找到同一时刻、同一家店的所有订单，一起处理
        while (j < m && orders[j] == orders[i]) j++;

        int ts = orders[i].first;
        int id = orders[i].second;
        int cnt = j - i; // 这个时刻该店收到的订单数量
        i = j; // 更新 i 到下一个不同的订单位置

        // --- 处理该店在两次订单之间的空闲掉分 ---
        // 掉分数量 = 当前时刻 - 上次时刻 - 1 (中间经过的完整时间单位)
        score[id] -= ts - last[id] - 1;
        if (score[id] < 0) score[id] = 0; // 最低减到 0
        if (score[id] <= 3) st[id] = false; // 优先级 <= 3，移出缓存

        // --- 处理当前订单加分 ---
        score[id] += cnt * 2;
        if (score[id] > 5) st[id] = true; // 优先级 > 5，加入缓存

        // 更新该店最后一次收到订单的时间
        last[id] = ts;
    }

    // 3. 最后收尾：计算从“最后一单”到“截止时刻 T”的掉分
    int res = 0;
    for (int i = 1; i <= n; i++) {
        if (last[i] < t) {
            score[i] -= t - last[i];
            if (score[i] <= 3) st[i] = false;
        }
        // 统计最终在缓存中的店铺数量
        if (st[i]) res++;
    }

    printf("%d\n", res);

    return 0;
}