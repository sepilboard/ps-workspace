#include <bits/stdc++.h>
#define FASTIO ios_base::sync_with_stdio(false), cin.tie(nullptr), cout.tie(nullptr);
using namespace std;
typedef long long ll;

regex pattern;

void solve()
{    
    string s;   
    cin >> s;

    if(regex_match(s, pattern)) cout << "YES\n";
    else cout << "NO\n";
}

signed main()
{
    FASTIO;

    pattern.assign("(100+1+|01)+");

    int tc = 1; cin >> tc;
    while(tc--) solve();
    return 0;
}