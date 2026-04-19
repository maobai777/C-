#include <iostream>
#include <queue>
#include <vector>
#include <cstring>

using namespace std;

// 定义坐标结构体
struct Point {
    int x, y, dist;
};

int R, C;
char maze[210][210];
bool visited[210][210];

// 四个方向：上、下、左、右
int dx[] = {-1, 1, 0, 0};
int dy[] = {0, 0, -1, 1};

int bfs(int startX, int startY) {
    queue<Point> q;
    q.push({startX, startY, 0});
    visited[startX][startY] = true;

    while (!q.empty()) {
        Point curr = q.front();
        q.pop();

        // 如果到达终点，返回当前步数
        if (maze[curr.x][curr.y] == 'E') {
            return curr.dist;
        }

        // 尝试向四个方向移动
        for (int i = 0; i < 4; i++) {
            int nx = curr.x + dx[i];
            int ny = curr.y + dy[i];

            // 边界检查、障碍物检查、访问检查
            if (nx >= 0 && nx < R && ny >= 0 && ny < C && 
                maze[nx][ny] != '#' && !visited[nx][ny]) {
                visited[nx][ny] = true;
                q.push({nx, ny, curr.dist + 1});
            }
        }
    }

    return -1; // 无法到达终点
}

void solve() {
    cin >> R >> C;
    int startX, startY;
    
    // 初始化访问标记数组
    memset(visited, false, sizeof(visited));

    for (int i = 0; i < R; i++) {
        for (int j = 0; j < C; j++) {
            cin >> maze[i][j];
            if (maze[i][j] == 'S') {
                startX = i;
                startY = j;
            }
        }
    }

    int result = bfs(startX, startY);
    if (result == -1) {
        cout << "oop!" << endl;
    } else {
        cout << result << endl;
    }
}

int main() {
    int T;
    cin >> T;
    while (T--) {
        solve();
    }
    return 0;
}