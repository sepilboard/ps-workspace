#include <bits/stdc++.h>
#define FASTIO ios_base::sync_with_stdio(false), cin.tie(nullptr), cout.tie(nullptr);
using namespace std;
typedef long long ll;



int main()
{
    FASTIO;
    
    int N, M, K;
    cin >> N >> M >> K;
    
    vector<vector<char>> a(N+1, vector<char>(M+1));
    for(int i = 1; i<=N; i++){
        for(int j = 1; j<=M; j++){
            cin >> a[i][j];
        }
    }

    vector<vector<int>> jpsum(N+1, vector<int>(M+1, 0));
    vector<vector<int>> opsum(N+1, vector<int>(M+1, 0));
    vector<vector<int>> ipsum(N+1, vector<int>(M+1, 0));

    for(int i = 1; i<=N; i++){
        for(int j = 1; j<=M; j++){
            jpsum[i][j] = jpsum[i-1][j] + jpsum[i][j-1] - jpsum[i-1][j-1];
            opsum[i][j] = opsum[i-1][j] + opsum[i][j-1] - opsum[i-1][j-1];
            ipsum[i][j] = ipsum[i-1][j] + ipsum[i][j-1] - ipsum[i-1][j-1];

            if(a[i][j] == 'J'){
                jpsum[i][j]++;
            }
            else if(a[i][j] == 'O'){
                opsum[i][j]++;
            }
            else{
                ipsum[i][j]++;
            }
        }
    }

    for(int q = 0; q<K; q++){
        int lx, ly, rx, ry;
        cin >> lx >> ly >> rx >> ry;
        
        int jcnt = jpsum[rx][ry] - jpsum[lx-1][ry] - jpsum[rx][ly-1] + jpsum[lx-1][ly-1];
        int ocnt = opsum[rx][ry] - opsum[lx-1][ry] - opsum[rx][ly-1] + opsum[lx-1][ly-1];
        int icnt = ipsum[rx][ry] - ipsum[lx-1][ry] - ipsum[rx][ly-1] + ipsum[lx-1][ly-1];

        cout << jcnt << " " << ocnt <<" " << icnt <<"\n";
    }
    
    return 0;
}