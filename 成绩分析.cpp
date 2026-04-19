#include <iostream>
#include <iomanip> // 用于控制保留两位小数
#include <algorithm> // 包含 max 和 min 函数

using namespace std;

int main() {
    int n;
    if (!(cin >> n)) return 0;

    int max_score = -1;    // 初始化为最小值，确保任何成绩都能更新它
    int min_score = 101;   // 初始化为最大值，确保任何成绩都能更新它
    double sum = 0;        // 使用 double 类型存储总分，方便后续计算平均分

    for (int i = 0; i < n; i++) {
        int score;
        cin >> score;

        // 更新最高分
        if (score > max_score) max_score = score;
        // 更新最低分
        if (score < min_score) min_score = score;
        
        // 累加总分
        sum += score;
    }

    // 输出最高分
    cout << max_score << endl;
    // 输出最低分
    cout << min_score << endl;
    // 输出平均分，保留两位小数
    cout << fixed << setprecision(2) << (double)sum/n << endl;

    return 0;
}