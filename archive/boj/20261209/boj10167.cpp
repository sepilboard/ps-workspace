#include <bits/stdc++.h>
#define FASTIO ios_base::sync_with_stdio(false), cin.tie(nullptr), cout.tie(nullptr);
using namespace std;
typedef long long ll;

struct Node
{
    ll sum = 0;
    ll prf_mx = -1e18;
    ll suf_mx = -1e18;
    ll tot_mx = -1e18;
};

struct Seg
{
    private:
        int N;
        vector<Node> tree;

        Node merge(Node& l, Node& r)
        {
            return {
                l.sum + r.sum,
                max(l.prf_mx, l.sum + r.prf_mx),
                max(r.suf_mx, l.suf_mx + r.sum),
                max({l.tot_mx, r.tot_mx, l.suf_mx+r.prf_mx})
            };
        }

        void pull(int node) { tree[node] = merge(tree[2*node], tree[2*node+1]); }

        void build(int node, int l, int r)
        {
            if(l == r){
                tree[node].sum = 0;
                tree[node].prf_mx = 0;
                tree[node].suf_mx = 0;
                tree[node].tot_mx = 0;
                return;
            }

            int mid = (l+r)/2;
            build(2*node, l, mid);
            build(2*node+1, mid+1, r);

            pull(node);
        }

        void upd(int node, int l, int r, int idx, ll val)
        {
            if(idx<l || r<idx) return;
            if(l == r){
                tree[node].sum += val;
                tree[node].tot_mx += val;
                tree[node].prf_mx += val;
                tree[node].suf_mx += val;
                return;
            }

            int mid = (l+r)/2;
            upd(2*node, l, mid, idx, val);
            upd(2*node+1, mid+1, r, idx, val);

            pull(node);
        }

        Node qry(int node, int l, int r, int ql, int qr)
        {
            if(qr<l || r<ql)return Node();
            if(ql<=l && r<=qr) return tree[node];
            
            int mid = (l+r)/2;
            Node lnd = qry(2*node, l, mid, ql, qr);
            Node rnd = qry(2*node+1, mid+1, r, ql, qr);

            return merge(lnd, rnd);
        }

    public:
        Seg(int N): N(N), tree(4*N) { build(1, 0, N); }

        void upd(int idx, ll val) { upd(1, 0, N-1, idx, val); }
        ll qry() { return tree[1].tot_mx; }
};


struct WXY
{
    ll w, x, y;
};

vector<int> itox;
vector<int> itoy;

int xtoi(int x){ return lower_bound(itox.begin(), itox.end(), x) - itox.begin(); }
int ytoi(int x){ return lower_bound(itoy.begin(), itoy.end(), x) - itoy.begin(); }

int main()
{
    FASTIO;
    
    int N;
    cin >> N;
    vector<WXY> wxy(N);
    for(int i = 0; i<N; i++){
        cin >> wxy[i].x >> wxy[i].y >> wxy[i].w;
        
        itox.push_back(wxy[i].x);
        itoy.push_back(wxy[i].y);
    }

    sort(itox.begin(), itox.end());
    itox.erase(unique(itox.begin(), itox.end()), itox.end());
    sort(itoy.begin(), itoy.end());
    itoy.erase(unique(itoy.begin(), itoy.end()), itoy.end());

    int XN = itox.size();
    int YN = itoy.size();
    
    vector yw_each_x(XN, vector<pair<int, ll>>());

    for(int i = 0; i<N; i++){
        auto[w, x, y] = wxy[i];
        yw_each_x[xtoi(x)].push_back({ytoi(y), w});
    }

    ll ans = -1e18;
    for(int sx = 0; sx<XN; sx++){
        Seg seg(YN);
        for(int ex = sx; ex<XN; ex++){
            for(auto[y, w]: yw_each_x[ex]){
                seg.upd(y, w);
            }
            ans = max(ans, seg.qry());
        }
    }
    
    cout << ans << "\n";

    return 0;
}