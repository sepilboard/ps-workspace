#include <bits/stdc++.h>
#define FASTIO ios_base::sync_with_stdio(false), cin.tie(nullptr), cout.tie(nullptr);
using namespace std;
typedef long long ll;

int dx[8] = {0, 0, 1, -1, -1, -1, 1, 1};
int dy[8] = {1, -1, 0, 0, -1, 1, -1, 1};

int main()
{
    FASTIO;
    
    int N;
    cin >> N;

    vector a(N+2, vector<int>(N+2, -1));
    vector vst(N+2, vector(N+2, vector<char>(4, true)));
    for(int i = 1; i<=N; i++){
        for(int j = 1; j<=N; j++){
            cin >> a[i][j];
            vst[i][j][0] = false;
            vst[i][j][1] = false;
            vst[i][j][2] = false;
            vst[i][j][3] = false;
        }
    }

    queue<array<int, 4>> q;
    vst[1][1][0] = true;
    vst[1][1][1] = true;
    vst[1][1][2] = true;
    vst[1][1][3] = true;
    q.push({1, 1, 1, 1});
    while(!q.empty()){
        auto[x, y, dir, cnt] = q.front();
        q.pop();

        if(x == N && y == N){
            cout << cnt <<"\n";
            return 0;
        }

        for(int t = 0; t<4; t++){
            int nx = x+dx[t];
            int ny = y+dy[t];

            if(vst[nx][ny][t]) continue;
            if(!(cnt&1) && !(a[nx][ny]>a[x][y])) continue;
            else if((cnt&1) && !(a[nx][ny]<a[x][y])) continue;

            q.push({nx, ny, t, cnt+1});
            vst[nx][ny][t] = true;
        }
    }

    cout << "-1\n";
    
    return 0;
}