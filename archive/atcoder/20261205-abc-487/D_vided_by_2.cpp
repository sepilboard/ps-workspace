#include <bits/stdc++.h>
#define FASTIO ios_base::sync_with_stdio(false), cin.tie(nullptr), cout.tie(nullptr);
using namespace std;
typedef long long ll;



int main()
{
    FASTIO;
    
    int A, B;
    cin >> A >> B;

    int cnt = 1;
    int cur = A;

    if(cur >= B){
        cout << "1\n";
        return 0;
    }
    
    for(int i = 0; i<100; i++){
        cnt++;
        cur += A/2;
        if(cur >= B){
            break;
        }
        A = (A+1)/2;
    }

    if(cnt == 101) cout << "-1\n";
    else cout << cnt << "\n";

    return 0;
}