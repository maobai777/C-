#include<bits/stdc++.h>

using namespace std;

const int N = 1010;
int a[N], f[N];

int main() {
    int n;
    cin >> n;

    // 输入序列
    for (int i = 1; i <= n; i++) cin >> a[i];

    int res = 0;
    fill(f + 1, f + n + 1, 1);
    
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j < i; j++) {
            if (a[j] < a[i]) {
                // 如果前面的数比当前数小，尝试更新长度
                f[i] = max(f[i], f[j] + 1);
            }
        }
        // 记录全局最大值
        res = max(res, f[i]);
    }

    cout << res << endl;

    return 0;
}

