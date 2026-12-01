#include <bits/stdc++.h>
#define FASTIO ios_base::sync_with_stdio(false), cin.tie(nullptr), cout.tie(nullptr);
using namespace std;
typedef long long ll;

#define INF numeric_limits<int>::max()

int main()
{
    FASTIO;
    
    int N, V;
    cin >> N >> V;
    
    vector<int> a(N+1);
    for(int i = 0; i<N; i++){
        cin >> a[i];
    }
    
    vector<vector<vector<int>>> dp(1001, vector<vector<int>>(1001, vector<int>(2, INF)));
    dp[a[0]][a[0]][1] = 1;

    int ans = INF;
    for(int i = 1; i<N; i++){
        vector<vector<vector<int>>> ndp(1001, vector<vector<int>>(1001, vector<int>(2, INF)));
        for(int mn = 0; mn<=1000; mn++){
            for(int mx = 0; mx<=1000; mx++){

                if(dp[mn][mx][1] != INF)
                ndp[mn][mx][0] = min(ndp[mn][mx][0], dp[mn][mx][1]);

                int nxt_mn = min(mn, a[i]);
                int nxt_mx = max(mx, a[i]);

                if(dp[mn][mx][1] != INF){
                    ndp[nxt_mn][nxt_mx][1] = min(ndp[nxt_mn][nxt_mx][1], dp[mn][mx][1]+1);
                }
                if(dp[mn][mx][0] != INF){
                    ndp[nxt_mn][nxt_mx][1] = min(ndp[nxt_mn][nxt_mx][1], dp[mn][mx][0]+1);
                }
                
                if(nxt_mx-nxt_mn >= V){
                    ans = min(ans, ndp[nxt_mn][nxt_mx][1]);
                }
            }
        }
        dp.swap(ndp);
    }
    cout << min(ans, N) << "\n";
    
    return 0;
}