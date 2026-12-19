#include <bits/stdc++.h>
#include <climits>

using namespace std;

#define ll long long

ifstream fin("reinvent.in");
ofstream fout("reinvent.out");

typedef pair<ll, ll> ip;

vector<vector<ll>> adj;
vector<ip> noduri;

int main(){

    ll N, M, X;
    fin >> N >> M >> X;

    adj.resize(N + 1);
    noduri.resize(N + 1);

    for(int i = 1; i <= M; i++){
        ll a, b;
        fin >> a >> b;

        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    vector<ll> step;
    for(int i = 1; i <= X; i++){
        ll v; fin >> v;
        noduri[v] = {v, 0};
        step.push_back(v);
    }
    
    while(!step.empty()){
        ll lans = LLONG_MAX;
        vector<ll> newstep;
        for(auto v : step){
            for(auto c : adj[v]){
                if(noduri[c].first == 0){
                    noduri[c] = {noduri[v].first, noduri[v].second + 1};                    
                    newstep.push_back(c);
                    continue;
                }
                if(noduri[c].first == noduri[v].first) continue;
                lans = min(lans, noduri[c].second + noduri[v].second + 1);
            }
        }
        // for(int i = 1; i <= N; i++){
        //     cout << i << ": ";
        //     cout << noduri[i].first << ' ' << noduri[i].second << '\n';
        // }
        if(lans != LLONG_MAX) {
            fout << lans << '\n';
            break;
        }
        step = newstep;
    }


    return 0;
}