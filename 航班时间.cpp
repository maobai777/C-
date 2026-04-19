#include <iostream>
#include <cstdio>
#include <string>

using namespace std;

// 将时间字符串转换为总秒数
long long get_seconds() {
    int h1, m1, s1, h2, m2, s2, d = 0;
    string line;
    getline(cin, line);
    if (line.empty()) getline(cin, line); // 处理可能的空行

    // 技巧：利用 sscanf 解析格式，如果能读到 (+d) 则 d 会被赋值
    if (sscanf(line.c_str(), "%d:%d:%d %d:%d:%d (+%d)", &h1, &m1, &s1, &h2, &m2, &s2, &d) < 7) {
        // 如果没读到 d，说明不跨天或跨天格式不标准，补读一遍确认
        d = 0;
        sscanf(line.c_str(), "%d:%d:%d %d:%d:%d", &h1, &m1, &s1, &h2, &m2, &s2);
    }

    long long start = h1 * 3600 + m1 * 60 + s1;
    long long end = h2 * 3600 + m2 * 60 + s2 + (long long)d * 86400;
    
    return end - start;
}

int main() {
    int T;
    scanf("%d\n", &T); // 读取组数，并消耗掉换行符
    while (T--) {
        long long time1 = get_seconds(); // 去程差
        long long time2 = get_seconds(); // 回程差
        
        long long total_seconds = (time1 + time2) / 2;
        
        // 将秒数转回 hh:mm:ss
        int h = total_seconds / 3600;
        int m = (total_seconds % 3600) / 60;
        int s = total_seconds % 60;
        
        printf("%02d:%02d:%02d\n", h, m, s);
    }
    return 0;
}