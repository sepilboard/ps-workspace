#include <bits/stdc++.h>
#define FASTIO ios_base::sync_with_stdio(false), cin.tie(nullptr), cout.tie(nullptr);
using namespace std;
typedef long long ll;



int main()
{
    FASTIO;
    
    int N;
    cin >> N;

    multiset<ll> st;
    ll tot = 0LL;
    for(int i = 0; i<2*N; i++){
        int x;
        cin >> x;
        st.insert(x);

        tot += x;
    }

    tot /= (N+1);

    vector<ll> psum(N+2);
    vector<ll> ssum(N+2);
    
    auto it = st.find(tot);
    psum[N] = *it;
    st.erase(it);

    it = st.find(tot);
    ssum[1] = *it;
    st.erase(it);

    int l = 1;
    int r = N;
    const int INF_A = 1'000'000'000;
    while(!st.empty()){
        it = st.begin();
        
        ll nxt_psum = psum[r]-((*it)-ssum[r+1]);
        int __cnt = st.count(nxt_psum);
        ll __A = psum[r]-nxt_psum;
        if((-INF_A <= __A && __A <= INF_A) && (__cnt >= 2 || (__cnt == 1 && *it != nxt_psum))){
            psum[r-1] = nxt_psum;
            ssum[r] = *it;

            st.erase(it);
            st.erase(st.find(nxt_psum));
            r--;
        }

        else{
            ll nxt_ssum = ssum[l] - ((*it)-psum[l-1]);
            ssum[l+1] = nxt_ssum;
            psum[l] = *it;

            st.erase(it);
            st.erase(st.find(nxt_ssum));
            l++;
        }
    }

    for(int i = 1; i<=N; i++){
        cout << psum[i]-psum[i-1] <<" ";
    }
    
    return 0;
}