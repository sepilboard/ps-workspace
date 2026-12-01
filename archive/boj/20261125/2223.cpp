#include <bits/stdc++.h>
#define FASTIO ios_base::sync_with_stdio(false), cin.tie(nullptr), cout.tie(nullptr);
using namespace std;
typedef long long ll;



int main()
{
    FASTIO;
    
    int T, X, N;
    cin >> T >> X >> N;

    vector<array<int, 2>> ds(N);
    for(int i = 0; i<N; i++){
        cin >> ds[i][0] >> ds[i][1];
    }

    ll lo = 0, hi = T+1;
    while(lo+1<hi){
        ll mid = lo+hi>>1;
        ll &cnt = mid;
        
        bool flag = true;
        for(auto[d, s]: ds){
            ll cur_cnt = d/s;
            if(d%s == 0){
                cur_cnt--;
            }
            cur_cnt += max(0LL, T-cur_cnt)/2;

            if(cur_cnt<cnt){
                flag = false;
                break;
            }
        }

        if(flag) lo = mid;
        else hi = mid;
    }

    cout << lo*X <<"\n";

    return 0;
}