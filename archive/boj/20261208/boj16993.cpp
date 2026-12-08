#include <bits/stdc++.h>
#define FASTIO ios_base::sync_with_stdio(false), cin.tie(nullptr), cout.tie(nullptr);
using namespace std;
typedef long long ll;

struct Node
{
    int sum = 0;
    int prfx_mx = -1e+9-1;
    int sufx_mx = -1e+9-1;;
    int tot_mx = -1e+9-1;;
};

struct Seg
{
    private:
        int N;
        vector<Node> tree;

        Node merge(const Node &l, const Node &r)
        {
            return {
                l.sum + r.sum,
                max(l.prfx_mx, l.sum + r.prfx_mx),
                max(r.sufx_mx, l.sufx_mx + r.sum),
                max({l.tot_mx, r.tot_mx, l.sufx_mx + r.prfx_mx})
            };
        }

        void pull(int node)
        {   
            tree[node] = merge(tree[2*node], tree[2*node+1]);
        }
        
        void upd(int node, int l, int r, int idx, int val)
        {
            if(idx<l || r<idx) return;
            if(l == r){
                tree[node] = {val, val, val, val};
                return;
            }

            int mid = (l+r)/2;
            upd(2*node, l, mid, idx, val);
            upd(2*node+1, mid+1, r, idx, val);

            pull(node);
        }

        Node qry(int node, int l, int r, int ql, int qr)
        {
            if(r<ql || qr<l){
                Node iden;
                return iden;
            }
            if(ql<= l && r <= qr){
                return tree[node];
            }

            int mid = (l+r)/2;
            Node lnode = qry(2*node, l, mid, ql, qr);
            Node rnode = qry(2*node+1, mid+1, r, ql, qr);

            return merge(lnode, rnode);
        }
        
    public:
        Seg(int N) : N(N), tree(4*N) {}

        void upd(int idx, int val){
            upd(1, 1, N, idx, val);
        }

        int qry(int ql, int qr){
            return qry(1, 1, N, ql, qr).tot_mx;
        }
        
};

int main()
{
    FASTIO;
    
    int N;
    cin >> N;

    Seg seg(N);
    for(int i = 1; i<=N; i++){
        int x;
        cin >> x;
        seg.upd(i, x);
    }

    int Q;
    cin >> Q;
    for(int q = 0; q<Q; q++){
        int l, r;
        cin >> l >> r;
        cout << seg.qry(l, r) <<"\n";
    }
    
    return 0;
}