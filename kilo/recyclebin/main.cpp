#include <bits/stdc++.h>

using namespace std;

#define ll long long

ifstream fin("recyclebin.in");
ofstream fout("recyclebin.out");

ll dp[1005][1005];
ll v[1005];

ll sp[1005];
ll prefixmin[1005];

int main(){

    ll N;
    fin >> N;

    for(int i = 1; i <= N; i++){
        fin >> v[i]; 
        sp[i] = sp[i - 1] + v[i];
    }

    for(int i = 1; i <= N; i++){
        prefixmin[i] = min(prefixmin[i - 1], sp[i - 1]);
    }
    
    /*
    for(int i = 0; i <= N; i++){
        cout << i << ":";
        cout << sp[i] << ' ';
    } cout << '\n';
    for(int i = 0; i <= N; i++){
        cout << i << ":";
        cout << prefixmin[i] << ' ';
    } cout << '\n';
    */

    for(int i = 1; i < 1005; i++){
        for(int j = 0; j < 1005; j++){
            dp[i][j] = -9'999'999'999;
        }
    }
    
    for(int i = 1; i <= N; i++){
        dp[i][0] = sp[i] - prefixmin[i];
        for(int mask = 0; mask < i; mask++){
            dp[i][mask] = max(
                dp[i][mask],
                dp[i - 1][mask] + v[i]
            );
            for(int bit = 0; (1 << bit) <= mask; bit++){
                if(((mask >> bit) & 1) == 0) continue;
                if((mask - (1 << bit)) <= (i - (1 << bit) - 1))
                    dp[i][mask] = max(
                        dp[i][mask],
                        dp[i - (1 << bit) - 1][mask - (1 << bit)] + v[i]
                    );

            }


        }
    }

    /*
    for(int i = 1; i <= N; i++){
        for(int j = 0; j <= N; j++){
            if(dp[i][j] != -9999999999) cout << dp[i][j] << ' ';
            else cout << "/ ";
        } cout << '\n';
    }
        */

    ll ans = 0;

    for(int i = 0; i < 1005; i++){
        for(int j = 0; j < 1005; j++){
           ans = max(ans, dp[i][j]);
        }
    }
    
    fout << ans << '\n';

    return 0;
}