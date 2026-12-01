#include <bits/stdc++.h>
#define FASTIO ios_base::sync_with_stdio(false), cin.tie(nullptr), cout.tie(nullptr);
using namespace std;
typedef long long ll;

void solve()
{
    int N;
    cin >> N;
    
    vector<int> a(N+2);
    for(int i = 1; i<=N; i++){
        cin >> a[i];
    }

    vector<int> pmin(N+2);
    vector<int> smin(N+2);
    pmin[0] = 1e+9;
    smin[N+1] = 1e+9;
    for(int i = 1; i<=N; i++){
        pmin[i] = min(pmin[i-1], a[i]);
    }
    for(int i = N; i>=1; i--){
        smin[i] = min(smin[i+1], a[i]);
    }

    ll ans = 0LL;
    for(int i = 1; i<=N; i++){
        int lo, hi, l, r;

        lo = 0, hi = i;
        while(lo+1 < hi){
            int mid = lo+hi>>1;
            if(pmin[mid] < a[i]) hi = mid;
            else hi = mid;
        }
        l = hi;

        lo = i, hi = N+1;
        while(lo+1 < hi){
            int mid = lo+hi>>1;
            if(smin[mid] > a[i]) lo = mid;
            else hi = mid;
        }
        r = lo;
        
        cout << i <<": " << l <<"," << r <<"\n";

        if(l == i || i == r){
            ans += r-l+1;
        }
        else{
            ans += 2;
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