#include <bits/stdc++.h>
#define FASTIO ios_base::sync_with_stdio(false), cin.tie(nullptr), cout.tie(nullptr);
using namespace std;
typedef long long ll;



int main()
{
    FASTIO;
    int N;
    string name;
    cin >> N >> name;

    vector<string> s(N);
    for(int i = 0; i<N; i++){
        cin >> s[i];
    }
    
    int ans = 0;
    for(int i = 0; i<N; i++){
        for(int sidx = 0; sidx<s[i].length(); sidx++){
            bool flag = false;
            for(int itv = 1; itv<s[i].length(); itv++){
                // cout << i <<"," << sidx << "," << itv <<"\n";
                bool satisfied = true;
                for(int nidx = 0; nidx<name.length(); nidx++){
                    if(sidx + nidx*itv >= s[i].length()){
                        satisfied = false;
                        break;
                    }
                    if(name[nidx] != s[i][sidx + nidx*itv]){
                        satisfied = false;
                        break;
                    }
                }
                if(satisfied){
                    flag = true;
                    ans++;
                    break;
                }
            }
            if(flag){
                break;
            }
        }
    }

    cout << ans << "\n";
    
    return 0;
}