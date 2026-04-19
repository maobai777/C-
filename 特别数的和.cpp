#include <iostream>

using namespace std;

// 检查数字 x 的数位中是否包含 2, 0, 1, 9
bool check(int x) {
    int temp = x;
    while (temp > 0) {
        int digit = temp % 10; // 取出当前最低位
        if (digit == 2 || digit == 0 || digit == 1 || digit == 9) {
            return true;
        }
        temp /= 10; // 删掉最低位，继续检查下一位
    }
    return false;
}

int main() {
    int n;
    if (!(cin >> n)) return 0;

    long long sum = 0; // 结果可能较大，用 long long 比较稳妥

    for (int i = 1; i <= n; i++) {
        if (check(i)) {
            sum += i;
        }
    }

    cout << sum << endl;

    return 0;
}