#include <bits/stdc++.h>
#define FASTIO ios_base::sync_with_stdio(false), cin.tie(nullptr), cout.tie(nullptr);
using namespace std;
typedef long long ll;



int main()
{
    FASTIO;
    
    string s;
    cin >> s;

    int N = s.length();
    
    string ans(N, numeric_limits<char>::max());
    for(int i = 1; i<N-1; i++){
        for(int j = i+1; j<N; j++){
            string tans = s;
            
            reverse(tans.begin(), tans.begin()+i);
            reverse(tans.begin()+i, tans.begin()+j);
            reverse(tans.begin()+j, tans.end());

            ans = min(ans, tans);
        }
    }

    cout << ans << "\n";
    
    return 0;
}