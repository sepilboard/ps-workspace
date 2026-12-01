#include <bits/stdc++.h>
#define FASTIO ios_base::sync_with_stdio(false), cin.tie(nullptr), cout.tie(nullptr);
using namespace std;
typedef long long ll;



int main()
{
    FASTIO;
    
    int N, M;
    cin >> N >> M;
    
    vector<int> idg(N+1, 0);
    vector adj(N+1, vector<int>());
    
    for(int i = 0; i<M; i++){
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
        idg[b]++;
    }

    queue<array<int, 2>> q;
    vector<int> ans(N+1);
    for(int i = 1; i<=N; i++){
        if(idg[i]) continue;
        q.push({i, 1});
        ans[i] = 1;
    }

    while(!q.empty()){
        auto[cur, d] = q.front();
        q.pop();

        for(int nxt: adj[cur]){
            if(--idg[nxt] == 0){
                q.push({nxt, d+1});
                ans[nxt] = d+1;
            }
        }
    }

    for(int i = 1; i<=N; i++){
        cout << ans[i] << " ";
    }
    
    
    return 0;
}