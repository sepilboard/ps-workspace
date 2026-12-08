#include <bits/stdc++.h>
#define FASTIO ios_base::sync_with_stdio(false), cin.tie(nullptr), cout.tie(nullptr);
using namespace std;
typedef long long ll;



int main()
{
    FASTIO;
    
    int N;
    cin >> N;

    vector<int> a(N);
    for(int i = 0; i<N; i++){
        cin >> a[i];
        a[i] -= i;
    }

    ll ans = 0LL;
    priority_queue<pair<int, int>> pq;
    for(int i = 0; i<N; i++){
        pq.push({a[i], 2*1});
        int incrs_slope = 1;

        while(incrs_slope > 0){
            auto[x, slope] = pq.top();
            
            if(x < a[i]) break;

            pq.pop();
            int use = min(incrs_slope, slope);

            incrs_slope -= use;
            slope -= use;
            ans += 1LL*use*(x-a[i]);
            
            if(slope>0){
                pq.push({x, slope});
                break;
            }
        }
    }

    cout << ans << "\n";
    
    return 0;
}