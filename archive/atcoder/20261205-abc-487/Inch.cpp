#include <bits/stdc++.h>
#define FASTIO ios_base::sync_with_stdio(false), cin.tie(nullptr), cout.tie(nullptr);
using namespace std;
typedef long long ll;



int main()
{
    FASTIO;
    int A, B;

    cin >> A >> B;

    if(A*254 > B*100){
        cout << "A\n";
    }
    else{
        cout << "B\n";
    }
    
    return 0;
}