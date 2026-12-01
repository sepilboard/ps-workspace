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
    for(int i = 1; i<=N; i++){
        cin >> a[i];   
    }

    vector<int> pmax(N+1);
    for(int i = 1; i<=N; i++){
        pmax[i] = max(pmax[i-1], a[i]);
    }

    ll V = 0LL;
    for(int i = N; i>=1; i--){
        V += pmax[i];   
    }

    cout << ((V%3 == 0) ? "Delicious!\n" : "Oh My God!\n");
    
    return 0;
}