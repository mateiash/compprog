#pragma GCC optimize "Ofast"
#include <bits/stdc++.h>
#include <climits>

using namespace std;

#define ll long long

ifstream fin("arb.in");
ofstream fout("arb.out");

struct muchie {
    ll a;
    ll b;
    ll cost;
    ll inc;
};

vector<vector<ll>> adj;
vector<muchie> muchii;

ll ans = 0;

ll cost[100'005];
ll dmax[100'005];

void dfs(ll v, ll p){
    ll ajustare = 0;
    for(auto i : adj[v]){
        ll other;
        auto m = muchii[i];
        if(m.a == v) other = m.b;
        if(m.b == v) other = m.a;
        if(other == p) continue;

        dfs(other, v);
        
        cost[v] += min(cost[other], m.inc);
        dmax[v] = max(dmax[v], dmax[other] + m.cost);
    }

    ajustare = dmax[v];

    if(cost[v] == 0) {
        cost[v] = INT_MAX;
        return;
    }

    for(auto i : adj[v]){
        ll other;
        auto m = muchii[i];
        if(m.a == v) other = m.b;
        if(m.b == v) other = m.a;
        if(other == p) continue;

        ans += min(cost[other], m.inc) * (ajustare - (dmax[other] + m.cost));
    }
}

int main(){

    ll n;
    fin >> n;
    adj.resize(n + 1);

    for(int i = 0; i < n - 1; i++){
        ll a, b, cost, inc;
        fin >> a >> b >> cost >> inc;
        muchii.push_back({a, b, cost, inc});
        adj[a].push_back(i);
        adj[b].push_back(i);
    }

    dfs(1, 0);

    fout << ans << '\n';

    return 0;
}