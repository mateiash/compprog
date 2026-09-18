#include <bits/stdc++.h>
#include <climits>
#include <functional>
#include <queue>

using namespace std;

#define ll long long

ifstream fin("biom.in");
ofstream fout("biom.out");

typedef pair<ll, ll> ip;

int main(){

    ll N;
    ll A, B, C, D;
    fin >> N;
    fin >> A >> B >> C >> D;
    
    vector<vector<ip>> adj(N + 1);

    for(int i = 1; i <= N - 1; i++){
        adj[i].push_back({i + 1, A});
        adj[i + 1].push_back({i, B});
    }

    string s;
    fin >> s;

    ll last[26] = {};
    for(int i = 1; i <= N; i++){
        ll c = s[i - 1] - 'a';

        if(last[c] != 0){
            adj[i].push_back({last[c], D});
        }

        last[c] = i;
    }
    
    fill(last, last + 26, 0);
    for(int i = N; i >= 1; i--){
        ll c = s[i - 1] - 'a';

        if(last[c] != 0){
            adj[i].push_back({last[c], C});
        }

        last[c] = i;
    }

    vector<bool> vizitat(N + 1);
    vector<ll> dist(N + 1, (1LL<<20) * (1LL*INT_MAX));
    dist[1] = 0;

    priority_queue<ip, vector<ip>, greater<ip>> pq;

    pq.push({0, 1});

    while(!pq.empty()){
        ip topel;
        while(!pq.empty() && vizitat[pq.top().second]) pq.pop();
        if(pq.empty()) break;
        topel = pq.top();
        pq.pop();
        vizitat[topel.second] = true;
        if(topel.second == N) break;

        for(const auto& edge : adj[topel.second]){
            ll nd = edge.second + topel.first;
            if(nd >= dist[edge.first]) continue;
            dist[edge.first] = nd;
            pq.push({nd, edge.first});
        }
    }
    fout << dist[N] << '\n';

    return 0;
}