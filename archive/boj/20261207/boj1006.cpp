#include <bits/stdc++.h>
#define FASTIO ios_base::sync_with_stdio(false), cin.tie(nullptr), cout.tie(nullptr);
using namespace std;
typedef long long ll;

const int INF = 1e+9;

void solve()
{
    int N, w;
    cin >> N >> w;

    vector cost(N, vector<int>(2));
    for(int t = 0; t<2; t++){
        for(int i = 0; i<N; i++){
            cin >> cost[i][t];
        }
    }

    if(N == 1){
        cout << (cost[0][0] + cost[0][1] <= w ? 1 : 2) <<"\n";
        return;
    }

    int ans = INF;
    
    // 연결 X
    vector dp(N, vector<int>(4, INF));
    dp[0][0] = 0;
    for(int i = 0; i<N-1; i++){
        dp[i+1][0] = min(dp[i+1][0], dp[i][0]+2);
        if(cost[i][0] + cost[i][1] <= w) dp[i+1][0] = min(dp[i+1][0], dp[i][0]+1);
        if(cost[i][0] + cost[i+1][0] <= w) dp[i+1][1] = min(dp[i+1][1], dp[i][0]+2);
        if(cost[i][1] + cost[i+1][1] <= w) dp[i+1][2] = min(dp[i+1][2], dp[i][0]+2);
        if(cost[i][0] + cost[i+1][0] <= w && cost[i][1] + cost[i+1][1] <= w){
            dp[i+1][3] = min(dp[i+1][3], dp[i][0]+2);
        }

        if(dp[i][1] != INF){
            dp[i+1][0] = min(dp[i+1][0], dp[i][1]+1);
            if(cost[i][1] + cost[i+1][1] <= w) dp[i+1][2] = min(dp[i+1][2], dp[i][1]+1);
        }
        if(dp[i][2] != INF){
            dp[i+1][0] = min(dp[i+1][0], dp[i][2]+1);
            if(cost[i][0] + cost[i+1][0] <= w) dp[i+1][1] = min(dp[i+1][1], dp[i][2]+1);
        }
        if(dp[i][3] != INF){
            dp[i+1][0] = min(dp[i+1][0], dp[i][3]);
        }
    }

    if(dp[N-1][0] != INF){
        ans = min(ans, (dp[N-1][0] + (cost[N-1][0] + cost[N-1][1] <= w ? 1 : 2)));
    }
    if(dp[N-1][1] != INF) ans = min(ans, dp[N-1][1] + 1);
    if(dp[N-1][2] != INF) ans = min(ans, dp[N-1][2] + 1);
    if(dp[N-1][3] != INF) ans = min(ans, dp[N-1][3]);

    // for(int i = 0; i<N-1; i++){
    //     cout << dp[i][0] << "," << dp[i][1] <<"," << dp[i][2] <<"\n";
    // }

    // 둘 다 연결
    if(cost[0][0] + cost[N-1][0] <= w  && cost[0][1] + cost[N-1][1] <= w){
        dp = vector(N, vector<int>(4, INF));
        dp[0][3] = 2;
        for(int i = 0; i<N-1; i++){
            if(dp[i][0] != INF){
                dp[i+1][0] = min(dp[i+1][0], dp[i][0]+2);
                if(cost[i][0] + cost[i][1] <= w) dp[i+1][0] = min(dp[i+1][0], dp[i][0]+1);
                if(cost[i][0] + cost[i+1][0] <= w) dp[i+1][1] = min(dp[i+1][1], dp[i][0]+2);
                if(cost[i][1] + cost[i+1][1] <= w) dp[i+1][2] = min(dp[i+1][2], dp[i][0]+2);
                if(cost[i][0] + cost[i+1][0] <= w && cost[i][1] + cost[i+1][1] <= w){
                    dp[i+1][3] = min(dp[i+1][3], dp[i][0]+2);
                }
            }
    
            if(dp[i][1] != INF){
                dp[i+1][0] = min(dp[i+1][0], dp[i][1]+1);
                if(cost[i][1] + cost[i+1][1] <= w) dp[i+1][2] = min(dp[i+1][2], dp[i][1]+1);
            }
            if(dp[i][2] != INF){
                dp[i+1][0] = min(dp[i+1][0], dp[i][2]+1);
                if(cost[i][0] + cost[i+1][0] <= w) dp[i+1][1] = min(dp[i+1][1], dp[i][2]+1);
            }
            if(dp[i][3] != INF){
                dp[i+1][0] = min(dp[i+1][0], dp[i][3]);
            }
        }
    
        if(dp[N-1][0] != INF){
            ans = min(ans, dp[N-1][0]);
        }
    }
    // cout << ans << "\n";
    // 위 연결
    if(cost[0][0] + cost[N-1][0] <= w){
        dp = vector(N, vector<int>(4, INF));
        dp[0][1] = 1;
        for(int i = 0; i<N-1; i++){
            if(dp[i][0] != INF){
                dp[i+1][0] = min(dp[i+1][0], dp[i][0]+2);
                if(cost[i][0] + cost[i][1] <= w) dp[i+1][0] = min(dp[i+1][0], dp[i][0]+1);
                if(cost[i][0] + cost[i+1][0] <= w) dp[i+1][1] = min(dp[i+1][1], dp[i][0]+2);
                if(cost[i][1] + cost[i+1][1] <= w) dp[i+1][2] = min(dp[i+1][2], dp[i][0]+2);
                if(cost[i][0] + cost[i+1][0] <= w && cost[i][1] + cost[i+1][1] <= w){
                    dp[i+1][3] = min(dp[i+1][3], dp[i][0]+2);
                }
            }
    
            if(dp[i][1] != INF){
                dp[i+1][0] = min(dp[i+1][0], dp[i][1]+1);
                if(cost[i][1] + cost[i+1][1] <= w) dp[i+1][2] = min(dp[i+1][2], dp[i][1]+1);
            }
            if(dp[i][2] != INF){
                dp[i+1][0] = min(dp[i+1][0], dp[i][2]+1);
                if(cost[i][0] + cost[i+1][0] <= w) dp[i+1][1] = min(dp[i+1][1], dp[i][2]+1);
            }
            if(dp[i][3] != INF){
                dp[i+1][0] = min(dp[i+1][0], dp[i][3]);
            }
        }
    
        if(dp[N-1][0] != INF){
            ans = min(ans, dp[N-1][0] + 1);
        }
        if(dp[N-1][2] != INF){
            ans = min(ans, dp[N-1][2]);
        }
    }
    // cout << ans << "\n";

    // 밑 연결
    if(cost[0][1] + cost[N-1][1] <= w){
        dp = vector(N, vector<int>(4, INF));
        dp[0][2] = 1;
        for(int i = 0; i<N-1; i++){
            if(dp[i][0] != INF){
                dp[i+1][0] = min(dp[i+1][0], dp[i][0]+2);
                if(cost[i][0] + cost[i][1] <= w) dp[i+1][0] = min(dp[i+1][0], dp[i][0]+1);
                if(cost[i][0] + cost[i+1][0] <= w) dp[i+1][1] = min(dp[i+1][1], dp[i][0]+2);
                if(cost[i][1] + cost[i+1][1] <= w) dp[i+1][2] = min(dp[i+1][2], dp[i][0]+2);
                if(cost[i][0] + cost[i+1][0] <= w && cost[i][1] + cost[i+1][1] <= w){
                    dp[i+1][3] = min(dp[i+1][3], dp[i][0]+2);
                }
            }
    
            if(dp[i][1] != INF){
                dp[i+1][0] = min(dp[i+1][0], dp[i][1]+1);
                if(cost[i][1] + cost[i+1][1] <= w) dp[i+1][2] = min(dp[i+1][2], dp[i][1]+1);
            }
            if(dp[i][2] != INF){
                dp[i+1][0] = min(dp[i+1][0], dp[i][2]+1);
                if(cost[i][0] + cost[i+1][0] <= w) dp[i+1][1] = min(dp[i+1][1], dp[i][2]+1);
            }
            if(dp[i][3] != INF){
                dp[i+1][0] = min(dp[i+1][0], dp[i][3]);
            }
        }
    
        if(dp[N-1][0] != INF){
            ans = min(ans, dp[N-1][0] + 1);
        }
        if(dp[N-1][1] != INF){
            ans = min(ans, dp[N-1][1]);
        }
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