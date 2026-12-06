#include <bits/stdc++.h>
#define FASTIO ios_base::sync_with_stdio(false), cin.tie(nullptr), cout.tie(nullptr);
using namespace std;
typedef long long ll;



int main()
{
    FASTIO;
    int N, M;

    cin >> N >> M;
    
    vector<array<int, 2>> s(N);
    for(int i = 0; i<N; i++){
        cin >> s[i][0] >> s[i][1];
    }

    vector<array<int, 2>> t(M);
    set<pair<int, int>> T;
    for(int i = 0; i<M; i++){
        cin >> t[i][0] >> t[i][1];
        T.insert({t[i][0], t[i][1]});
    }

    sort(s.begin(), s.end());
    sort(t.begin(), t.end());

    int kx1 = t[0][0] - s[0][0];
    int ky1 = t[0][1] - s[0][1];
    int kx2 = t[M-1][0] - s[N-1][0];
    int ky2 = t[M-1][1] - s[N-1][1];

    set<pair<int, int>> S;
    for(int i = 0; i<N; i++){
        S.insert({s[i][0]+kx1, s[i][1]+ky1});
        S.insert({s[i][0]+kx2, s[i][1]+ky2});
    }

    // cout << kx1 <<" " << ky1 <<"\n";
    // cout << kx2 <<" " << ky2 <<"\n";

    // cout << "S\n";
    // for(auto[x, y] : S){
    //     cout << x <<" " << y <<"\n";
    // }
    // cout << "T\n";
    // for(auto[x, y] : T){
    //     cout << x <<" " << y <<"\n";
    // }

    if(S == T){
        cout << "2\n";
        cout << kx1 <<" " << ky1 <<"\n";
        cout << kx2 <<" " << ky2 <<"\n";
    }
    else{
        cout << "-1\n";
    }
    
    return 0;
}