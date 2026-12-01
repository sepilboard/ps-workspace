#include <bits/stdc++.h>
#define FASTIO ios_base::sync_with_stdio(false), cin.tie(nullptr), cout.tie(nullptr);
using namespace std;
typedef long long ll;

#define INF numeric_limits<int>::max()

struct Djs
{
    int N;
    vector<int> p;
    
    Djs(int N){
        this->N = N;
        p.resize(N+1);
        iota(p.begin(), p.end(), 0);
    }

    int find(int x)
    {
        if(x == p[x]) return x;
        else return p[x] = find(p[x]);
    }

    void merge(int x, int y)
    {
        x = find(x);
        y = find(y);

        if(x != y) p[x] = y;
    }

    void reset()
    {
        iota(p.begin(), p.end(), 0);
    }
};

void solve()
{
    int N;
    cin >> N;
    
    vector<array<int, 2>> xy(N);
    for(int i = 0; i<N; i++){
        cin >> xy[i][0] >> xy[i][1];
    }

    if(N <= 2){
        cout <<  "0\n";
        return;
    }

    auto f = [&](int mv) -> ll
    {
        vector<tuple<ll, int, int>> edges;
        for(int i = 0; i<N; i++){
            if(i == mv) continue;
            for(int j = i+1; j<N; j++){
                if(j == mv) continue;
                ll dx = abs(1LL*xy[i][0]-xy[j][0]);
                ll dy = abs(1LL*xy[i][1]-xy[j][1]);
                edges.emplace_back(dx+dy, i, j);   
            }
        }

        sort(edges.begin(), edges.end());
        
        Djs djs(N);
        int __vtx = 1;
        vector<tuple<ll, int, int>> use_edges;
        for(auto&[w, a, b]: edges){
            if(djs.find(a) == djs.find(b)) continue;

            djs.merge(a, b);
            use_edges.emplace_back(w, a, b);

            if(++__vtx == N-1) break;
        }

        ll ans = numeric_limits<ll>::max();
        for(int i = 0; i<N; i++){
            if(i == mv) continue;
            for(int j = 0; j<N; j++){
                if(j == mv) continue;

                int mv_x = xy[i][0];
                int mv_y = xy[j][1];
                
                auto new_edges = use_edges;
                for(int vtx = 0; vtx<N; vtx++){
                    if(vtx == mv) continue;
                    ll dx = abs(1LL*xy[vtx][0]-mv_x);
                    ll dy = abs(1LL*xy[vtx][1]-mv_y);

                    new_edges.emplace_back(dx+dy, vtx, mv);
                }

                sort(new_edges.begin(), new_edges.end());
                
                djs.reset();
                __vtx = 1;
                
                ll tans = 0LL;
                for(auto&[w, a, b]: new_edges){
                    if(djs.find(a) == djs.find(b)) continue;

                    djs.merge(a, b);
                    tans += w;
                    
                    if(++__vtx == N) break;
                }
                ans = min(ans, tans);
            }
        }

        return ans;
    };

    ll ans = numeric_limits<ll>::max();
    for(int mv = 0; mv<N; mv++){
        ans = min(ans, f(mv));
    }

    cout << ans << "\n";
}

signed main()
{
    FASTIO;
    int tc = 1; cin >> tc;
    while(tc--) solve();
    return 0;
}