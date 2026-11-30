#include <bits/stdc++.h>

using namespace std;

#define ll long long

const ll MOD = 666'013;

ifstream fin("liars.in");
ofstream fout("liars.out");

vector<vector<int>> adj;
int r[5'005];

// modurui ca nodul sa fie sincer
//cu r[v] - 1 fii mincinosi
ll dponest0[5'005];
// cu r[v] fii mincinosi
ll dponest1[5'005];

// moduri ca nodul sa fie mincinos
// cu r[v] - 1 fii mincinosi
ll dpmincinos0[5'005];
// cu oricati alticatva
ll dpmincinos1[5'005];
// cu r[v] - 1 mincinosi
ll dpmincinos2[5'005];

ll zeroes[5'005];

ll combi(int v, int p, int k, ll vals[], ll valsp[], ll valsneg[], ll valsnegp[]){
    vector<int> noduri={0};
    for(auto c : adj[v]){
        if(c != p) noduri.push_back(c);
    }
    vector<vector<ll>> mat(noduri.size() + 1,  vector<ll>(k + 1, 0));
    mat[0][0] = 1;
    for(int pos = 1; pos < noduri.size(); pos++){
        for(int kp = 1; kp <= pos; kp++){
            mat[pos][kp] = mat[pos-1][kp]*(valsneg[noduri[pos]] + valsnegp[noduri[pos]]) + 
                mat[pos-1][kp-1]*(vals[noduri[pos]] + valsp[noduri[pos]]);
            mat[pos][kp] %= MOD;
        }
    }

    return mat[noduri.size()-1][k];
}

ll combina(int v, int p, ll vals[], ll valsp[], ll valsneg[], ll valsnegp[]){
    ll ans = 1;
    vector<int> noduri={0};
    for(auto c : adj[v]){
        if(c != p) noduri.push_back(c);
    }
    for(int pos = 1; pos < noduri.size(); pos++){
        ans = ans * (vals[pos] + valsp[pos] + valsneg[pos] + valsnegp[pos]) % MOD;
    }
    return ans;
}

void dfs(int v, int p){
    for(auto c : adj[v]){
        if(c == p) continue;
        dfs(c, v);
    }

    dponest0[v] = combi(v, p, r[v] - 1 , dpmincinos0, dpmincinos1,
        dponest1, zeroes);
    dponest1[v] = combi(v, p, r[v], dpmincinos0, dpmincinos1, 
        dponest1, zeroes);

    dpmincinos0[v] = //combi(v, p, int k, long long *vals, long long *valsp, long long *valsneg, long long *valsnegp)

}

int main(){

    int N;
    fin >> N;

    for(int i = 1; i <= N; i++){
        fin >> r[i];
    }

    adj.resize(N + 1);
    for(int i = 1; i <= N - 1; i++){
        int a,b;
        fin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }


    dfs(1, 0);

    return 0;
}