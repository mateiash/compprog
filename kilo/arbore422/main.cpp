#include <bits/stdc++.h>

using namespace std;

#define ll long long
#define MOD 666013

ifstream fin("arbore.in");
ofstream fout("arbore.out");

#define SIZE 100'005

vector<vector<int>> adj;
ll fact[SIZE];
ll invfact[SIZE];

ll fastexp(ll a, ll e){
    ll r = 1;
    while(e){
        if(e&1){
            r*=a;
            r%=MOD;
        }

        a*=a;
        a%=MOD;

        e>>=1;
    }
    return r;
}


ll nck(int n, int k){
    return (
        fact[n] * invfact[n - k] % MOD
        * invfact[k] % MOD
    );
}

ll dp[100'005];
ll stsz[100'005];

void dfs(int v, int p){
    stsz[v] = 1;
    dp[v] = 1;
    for(auto c : adj[v]){
        if(c == p) continue;
        dfs(c, v);
        dp[v] = 
            //nck(stsz[v] + stsz[c], stsz[c]) * dp[v] * dp[c] % MOD;
            dp[v] * dp[c] * invfact[stsz[c]] % MOD;
        stsz[v] += stsz[c];
    }
    dp[v] = dp[v] * fact[stsz[v] - 1] % MOD;
}

int main(){
    int n; fin >> n;

    fact[0] = 1;
    for(int i = 1; i < SIZE; i++){
        fact[i] = fact[i-1] * i % MOD;
    }

    invfact[SIZE - 1] = fastexp(fact[SIZE - 1], MOD - 2);
    for(int i = SIZE - 2; i >= 0; i--){
        invfact[i] = invfact[i + 1] * (i + 1) % MOD;
    }

    adj.resize(n + 1);
    for(int i = 1; i <= n - 1; i++){
        int a, b;
        fin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }
    
    dfs(1, -1);

    fout << dp[1] << '\n';

    return 0;
}