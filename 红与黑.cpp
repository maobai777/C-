#include <bits/stdc++.h>
using namespace std;

const int N = 25;
bool st[N][N];
char g[N][N];
int dx[]= {1 , 0 , -1 , 0};
int dy[]= {0 , 1 , 0 , -1};
int w,h;

int dfs(int x, int y){
    st[x][y] = true;
    int cnt = 1;
    for (int i = 0; i < 4; i ++ ){
        int a = x + dx[i];
        int b = y + dy[i];
        if(a >= 0 && a < h && b >= 0 && b < w && g[a][b] == '.' && !st[a][b]){
            cnt += dfs(a, b);
        }
    }
    return 0;
}

int main()
{
    while(cin >> w >> h){
        int x, y;
        if(w == 0 && h == 0)
            break;
        for(int i = 0; i < w; i++){
            for(int j = 0; j < h; j++){
                cin >> g[i][j];
                if(g[i][j] == '@'){
                    x = i;
                    y = j;
                }
            }
        }
        memset(st, 0, sizeof st);
        
        cout<< dfs(x,y)<< endl;
        
    }
    return 0;
}