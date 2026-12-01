#include <bits/stdc++.h>
#define FASTIO ios_base::sync_with_stdio(false), cin.tie(nullptr), cout.tie(nullptr);
using namespace std;
typedef long long ll;

struct Djs
{
    int N;
    vector<int> p;
    vector<int> sz;

    Djs(int N)
    {
        this->N = N;
        p.resize(N+1);
        sz.assign(N+1, 1);
        iota(p.begin(), p.end(), 0);
    }

    int find(int x)
    {
        if(x == p[x]) return x;
        else return find(p[x]);
    }

    void merge(int x, int y)
    {
        x = find(x);
        y = find(y);
        
        if(x == y) return;
        if(sz[x]>sz[y]) swap(x, y);
        
        p[x] = y;
        sz[y] += sz[x];
    }

    int get_sz(int x)
    {
        return sz[find(x)];
    }
};

int main()
{
    FASTIO;
    
    int N;
    cin >> N;

    vector<ll> psum(N+1);
    vector<ll> ppsum(N+1);
    for(int i = 1; i<=N; i++){
        psum[i] = psum[i-1] + i;
        ppsum[i] = ppsum[i-1] + psum[i];
    }
    
    Djs djs(N);
    int x;
    ll prv_psum = 0LL;
    ll prv_ppsum = 0LL;
    for(int i = 1; i<N; i++){
        cin >> x;

        prv_psum -= psum[djs.get_sz(x)-1] + psum[djs.get_sz(x+1)-1];
        prv_ppsum -= ppsum[djs.get_sz(x)-1] + ppsum[djs.get_sz(x+1)-1];
        
        djs.merge(x, x+1);
        int sz = djs.get_sz(x);

        prv_psum += psum[sz-1];
        prv_ppsum += ppsum[sz-1];
        
        cout << prv_psum <<" " << prv_ppsum <<"\n";
    }

    return 0;
}