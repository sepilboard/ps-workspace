#include <bits/stdc++.h>
#define FASTIO ios_base::sync_with_stdio(false), cin.tie(nullptr), cout.tie(nullptr);
using namespace std;
typedef long long ll;

#define ICE -1
#define BAN -4

int dx[8] = {0, 0, 1, -1, -1, -1, 1, 1};
int dy[8] = {1, -1, 0, 0, -1, 1, -1, 1};

struct Djs
{
    int N;
    vector<int> parent;

    Djs(int N){
        this->N = N;
        parent.resize(N+1);
        iota(parent.begin(), parent.end(), 0);
    }

    int Find(int x)
    {
        if(parent[x] == x) return x;
        else return parent[x] = Find(parent[x]);
    }

    void Union(int x, int y)
    {
        x = Find(x);
        y = Find(y);

        if(x!=y) parent[x] = y;
    }
};

int main()
{
    FASTIO;
    
    int N, M;
    cin >> N >> M;

    vector a(N+2, vector<int>(M+2, BAN));
    vector<array<int,2>> L;
    for(int i = 1; i<=N; i++){
        for(int j = 1; j<=M; j++){
            char cur;
            cin >> cur;
            if(cur == '.') a[i][j] = 0;
            else if(cur == 'X') a[i][j] = ICE;
            else{
                L.push_back({i, j});
                a[i][j] = 0;
            }
        }
    }
    
    vector dist(N+2, vector<int>(M+2, 0));
    queue<array<int, 3>> q;
    vector bfs_vst(N+2, vector<char>(M+2, false));
    // vector dfs_vst(N+2, vector<char>(M+2, false));
    auto dfs = [&](auto&& self, int x, int y, int c) -> void
    {
        a[x][y] = c;
        
        for(int t = 0; t<4; t++){
            int nx = x + dx[t];
            int ny = y + dy[t];
            
            if(a[nx][ny] == ICE && !bfs_vst[x][y]){
                q.push({x, y, 0});
                bfs_vst[x][y] = true;
                continue;
            }
            if(a[nx][ny]) continue;

            self(self, nx, ny, c);
        }
    };

    int lake_cnt = 0;
    for(int i = 1; i<=N; i++){
        for(int j = 1; j<=M; j++){
            if(a[i][j]) continue;
            lake_cnt++;

            dfs(dfs, i, j, lake_cnt);
        }
    }
    
    Djs djs(lake_cnt);
    auto is_con = [&](void) -> bool
    {
        return djs.Find(a[L[0][0]][L[0][1]]) == djs.Find(a[L[1][0]][L[1][1]]);
    };

    if(is_con()){
        cout << 0;
        return 0;
    }

    while(!q.empty()){
        auto[x, y, d] = q.front();
        q.pop();

        for(int t = 0; t<4; t++){
            int nx = x+dx[t];
            int ny = y+dy[t];

            if(a[nx][ny] == BAN) continue;
            else if(a[nx][ny] == ICE){
                q.push({nx, ny, d+1});
                a[nx][ny] = a[x][y];
                dist[nx][ny] = d+1;
                continue;
            }
            else if(dist[nx][ny] <= d){
                djs.Union(a[x][y], a[nx][ny]);
                if(is_con()){
                    cout << d <<"\n";
                    return 0;
                }
            }            
        }
    }
    
    assert(false);
    return 0;
}