#include <bits/stdc++.h>
#define FASTIO ios_base::sync_with_stdio(false), cin.tie(nullptr), cout.tie(nullptr);
using namespace std;
typedef long long ll;



int main()
{
    FASTIO;
    
    int N;
    cin >> N;

    vector<int> a(N+1);
    vector<ll> psum(N+1);
    for(int i = 1; i<=N; i++){
        cin >> a[i];   
        psum[i] = psum[i-1] + a[i];
    }

    ll ans = 0LL;
    for(int i = 1; i<=N; i++){
        int sidx = partition_point(psum.begin(), psum.end(),
        [&](ll x){
            return 2*x <= psum[N]+psum[i];
        }) - psum.begin();
        int eidx = lower_bound(psum.begin(), psum.end(), psum[N]-psum[i]) - psum.begin();

        ans += max(0, eidx-sidx);
    }

    cout << ans << "\n";

    return 0;
}