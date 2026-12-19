#include <bits/stdc++.h>
#include <climits>

using namespace std;

#define ll long long

ifstream fin("anarhie.in");
ofstream fout("anarhie.out");

ll N;
vector<vector<ll>> adj;

ll vals[2005];
ll dp[2005][2005][4];
// 0 complet 1 min(scadere) 2 max(adunare)
// 3 m4g1k
ll stsz[2005];

void dfs(ll v, ll p){

    for(auto c : adj[v]){
        if(c == p) continue;
        dfs(c, v);
    }
    
    // cout << v << '\n';
    stsz[v] = 0;
    for(auto c : adj[v]){
        if(c == p) continue;
        for(ll vind = stsz[v]; vind >= 0; vind--){
            for(ll cind = stsz[c]; cind >= 0; cind--){
                if(vind + cind > N) continue;
                
                dp[v][cind + vind][0] = max(dp[v][cind + vind][0], dp[c][cind][0] + dp[v][vind][0]);
                dp[v][cind + vind][3] = max(dp[v][cind + vind][3], dp[c][cind][0] + dp[v][vind][3]);
                dp[v][cind + vind + 1][0] = max(dp[v][cind + vind + 1][0], dp[c][cind][1] + dp[v][vind][2]);
                dp[v][cind + vind + 1][0] = max(dp[v][cind + vind + 1][0], dp[c][cind][2] + dp[v][vind][1]);
                
                dp[v][cind + vind][1] = max(dp[v][cind + vind][1], dp[c][cind][0] + dp[v][vind][1]);
                dp[v][cind + vind][1] = max(dp[v][cind + vind][1], dp[c][cind][1] + dp[v][vind][3]);
                
                dp[v][cind + vind][2] = max(dp[v][cind + vind][2], dp[c][cind][0] + dp[v][vind][2]);
                dp[v][cind + vind][2] = max(dp[v][cind + vind][2], dp[c][cind][2] + dp[v][vind][3]);
            }
        }
        stsz[v] += stsz[c];
    }    


    // for(int ind = 0; ind < 3; ind++){
    //     cout << ind << ": ";    
    //     for(int j = 0; j <= stsz[v]; j++){
    //         cout << dp[v][j][ind] << ' ';
    //     } cout << '\n';
    // }

    for(ll i = stsz[v]; i >= 0; i--){
        dp[v][i][1] = max(dp[v][i][1], dp[v][i][3] - vals[v]);
        dp[v][i][2] = max(dp[v][i][2], dp[v][i][3] + vals[v]);

        dp[v][i + 1][0] = max(dp[v][i + 1][0], dp[v][i][1] + vals[v]);
        dp[v][i + 1][0] = max(dp[v][i + 1][0], dp[v][i][2] - vals[v]);
    }

    stsz[v]++;

    // cout << "yo" << endl;
    

    // for(int ind = 0; ind < 3; ind++){
    //     cout << ind << ": ";    
    //     for(int j = 0; j <= stsz[v]; j++){
    //         cout << dp[v][j][ind] << ' ';
    //     } cout << '\n';
    // }

    // cout << '\n';

}

int main(){

    fin >> N;

    for(int i = 1; i <= N; i++){
        fin >> vals[i];
    }

    adj.resize(N + 1);
    for(int i = 1; i <= N - 1; i++){
        ll a, b;
        fin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }


    for(int i = 1; i <= N; i++){
        for(int ind = 0; ind < 4; ind++){
            for(int j = 0; j <= N; j++){
                dp[i][j][ind] = INT_MIN;
            }
            dp[i][0][0] = 0;
            dp[i][0][3] = 0;
        }
    }

    dfs(1, 0);

    // for(int i = 1; i <= N; i++){
    //     cout << i << ":\n";
    //     for(int ind = 0; ind < 3; ind++){
    //         cout << ind << ": ";    
    //         for(int j = 0; j <= stsz[i]/2; j++){
    //             cout << dp[i][j][ind] << ' ';
    //         } cout << '\n';
    //     }
    // }
    for(int i = 1; i <= N; i++){
        fout << dp[1][i][0] << ' ';
    } fout << '\n';

    return 0;
}