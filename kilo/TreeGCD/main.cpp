#include <algorithm>
#include <bits/stdc++.h>

using namespace std;

#define ll long long

ifstream fin("treegcd.in");
ofstream fout("treegcd.out");

ll N, M;
vector<vector<ll>> divs(10'001);

vector<vector<ll>> adj;

vector<ll> dfs(int v, int p){
    vector<ll> ans(10001, -1);
    vector<ll> lazydiv(10001, 0);
    vector<ll> lazymul(10001, 0);
    vector<vector<ll>> idk;

    for(auto el : adj[v]){
        if(el == p) continue;
        idk.push_back(dfs(el, v));
    }


    for(int i = 2; i <= 10000; i++){
        ll ways = 1;
        for(auto v : idk){
            ll local = 0;
            for(auto d : divs[i])
        }
    }

}

int main(){
    fin >> N >> M;

    for(int i = 1; i <= 10'000; i++){
        for(int d = 1; d*d <= i; d++){
            if(i % d != 0) continue;
            divs[i].push_back(d);
            if(i / d != d) divs[i].push_back(i / d); 
        }
        sort(divs[i].begin(), divs[i].end()); 
    }

    adj.resize(N + 1);
    for(int i = 1; i <= N; i++){
        int a, b;
        fin >> a >> b;

        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    vector<ll> typeshit;

    return 0;
}