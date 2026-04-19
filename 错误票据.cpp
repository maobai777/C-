#include <iostream>
#include <algorithm>

using namespace std;

const int M = 100010;
int cnt[M];

int main() {
    int line;
    // 技巧：如果 cin 读不到 line 也会结束
    if (!(cin >> line)) return 0; 

    int Min = 100001, Max = 0, a;
    
    // 直接忽略行数，读取后面所有的 ID
    while (cin >> a) {
        cnt[a]++;
        if (a > Max) Max = a;
        if (a < Min) Min = a;
    }

    int m = 0, n = 0;
    for (int j = Min; j <= Max; j++) {
        if (cnt[j] == 0) m = j;      // 断号
        else if (cnt[j] == 2) n = j; // 重号
    }

    cout << m << " " << n << endl;
    return 0;
}