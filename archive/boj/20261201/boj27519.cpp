#include <bits/stdc++.h>
#define FASTIO ios_base::sync_with_stdio(false), cin.tie(nullptr), cout.tie(nullptr);
using namespace std;
typedef long long ll;

#define MOD 1'000'000'007

int main()
{
    FASTIO;
    
    int T;
    cin >> T;

    const int N = 100'000;

    vector<int> prime;
    vector<char> is_p(N+1, true);
    is_p[1] = false;
    is_p[N] = false;
    for(int i = 2; i<N; i++){
        if(!is_p[i]) continue;

        prime.push_back(i);
        for(ll j = 1LL*i*i; j<N; j+=i){
            is_p[j] = false;
        }
    }

    vector<int> dp(N+1);
    dp[0] = 1;
    for(int& p: prime){
        for(int i = 0; i<=N; i++){
            if(i+p > N) break;

            dp[i+p] = (dp[i+p] + dp[i])%MOD;
        }
    }

    int x;
    for(int q = 0; q<T; q++){
        cin >> x;
        cout << dp[x] <<"\n";
    }
    
    return 0;
}