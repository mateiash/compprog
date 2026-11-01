#include <bits/stdc++.h>

using namespace std;

#define ll long long

ifstream fin("treegcd.in");
ofstream fout("treegcd.out");

#define MOD 1'000'000'007

int N, M;

vector<vector<int>> adj;

int ciur[10'005];
int pur[10'005];
int nrf[10'005];


// cate cu fiecare
vector<vector<ll>> dp;
// cate cu multipli de i
vector<vector<ll>> mul;

vector<vector<ll>> divizori(10'005);
vector<vector<ll>> divizorireali(10'005);

void dfs(int n, int p){
    for(int i = 2; i <= M; i++){
        dp[n][i] = 1;
    }
    for(auto c : adj[n]){
        if(c == p) continue;
        dfs(c, n);
        for(int i = 2; i <= M; i++){
            ll r = 0;
            for(auto d : divizori[i]){
                if(nrf[d] % 2 == 1) r += mul[c][d];
                else r -= mul[c][d];
                r += MOD;
                r %= MOD;
            }
            dp[n][i] *= r;
            dp[n][i] %= MOD;
        }
    }

    for(int i = 2; i <= M; i++){
        for(int j = i; j <= M; j+=i){
            mul[n][i] += dp[n][j]; 
            mul[n][i] %= MOD; 
        }
    }

}

int main(){

    for(int i = 2; i <= 10'004; i++){
        if(ciur[i]) continue;
        for(int j = i; j <= 10'004; j+=i){
            ciur[j] = i;            
        }
    }

    // for(int i = 0; i < 32; i++){
    //     cout << i << ": ";
    //     cout << ciur[i];
    //     cout << '\n';
    // }

    bitset<10'005> frq(0);
    for(int i = 2; i <= 10'004; i++){
        frq = 0;
        int val = i;
        while(val > 1 && frq[ciur[val]] == 0){
            frq[ciur[val]] = 1;
            nrf[i]++;
            val /= ciur[val];
        }
        if(val == 1) pur[i] = 1;
    }

    for(int i = 2; i <= 10'004; i++){
        for(int j = 2; j*j <= i; j++){
            if(i % j) continue;
            if(pur[j]) divizori[i].push_back(j);
            if(pur[i / j] && j*j != i) divizori[i].push_back(i / j);
        }
        if(pur[i]) divizori[i].push_back(i);
    }

    // for(int i = 0; i < 32; i++){
    //     cout << i << ": ";
    //     for(int d : divizori[i]){
    //         cout << d << ' ';
    //     } cout << '\n';
    // }

    fin >> N >> M;
    dp.resize(N + 1, vector<ll>(M+1));
    mul.resize(N + 1, vector<ll>(M+1));
    adj.resize(N + 1);

    for(int i = 1; i <= N - 1; i++) {
        int a, b;
        fin >> a >> b;

        adj[a].push_back(b);
        adj[b].push_back(a);

    }


    dfs(1, -1);
    ll ans = 0;
    for(int i = 2; i <= M; i++){
        // cout << i << ": ";
        // cout << dp[1][i] << '\n'; 
        ans += dp[1][i];
        ans %= MOD;
    }

    fout << ans << '\n';

    return 0;
}