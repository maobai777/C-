#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

typedef long long LL;

// 在排序数组 arr 中找第一个大于等于 target 的下标
int get_less_count(const vector<int>& arr, int target) {
    int l = 0, r = arr.size() - 1;
    int ans = arr.size(); // 如果没找到，说明所有数都比 target 小，返回数组长度
    while (l <= r) {
        int mid = l + (r - l) / 2;
        if (arr[mid] >= target) {
            ans = mid; // 记录位置，并向左继续找更小的满足条件的下标
            r = mid - 1;
        } else {
            l = mid + 1;
        }
    }
    return ans; // 返回的下标值正好等于比 target 小的元素个数
}

// 在排序数组 arr 中找第一个严格大于 target 的下标
int get_greater_start(const vector<int>& arr, int target) {
    int l = 0, r = arr.size() - 1;
    int ans = arr.size(); // 如果没找到，说明没有数比 target 大
    while (l <= r) {
        int mid = l + (r - l) / 2;
        if (arr[mid] > target) {
            ans = mid; // 记录位置，并向左查找第一个大于的位置
            r = mid - 1;
        } else {
            l = mid + 1;
        }
    }
    return ans;
}

int main() {
    int n;
    if (!(cin >> n)) return 0;

    vector<int> a(n), b(n), c(n);
    for (int i = 0; i < n; i++) cin >> a[i];
    for (int i = 0; i < n; i++) cin >> b[i];
    for (int i = 0; i < n; i++) cin >> c[i];

    // 必须排序
    sort(a.begin(), a.end());
    sort(c.begin(), c.end());

    LL total = 0;
    for (int i = 0; i < n; i++) {
        int target = b[i];
        
        // A 中比 b[i] 小的个数
        LL countA = get_less_count(a, target);
        
        // C 中比 b[i] 大的个数 = 总数 - 第一个大于 b[i] 的下标
        LL countC = n - get_greater_start(c, target);
        
        total += countA * countC;
    }

    cout << total << endl;

    return 0;
}