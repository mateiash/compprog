#include <bits/stdc++.h>
#include <deque>

using namespace std;

#define ll long long

ifstream fin("ateleport.in");
ofstream fout("ateleport.out");

typedef pair<ll, ll> ip;
vector<vector<ip>> adj;

int main(){

    ll N, M, P, L, K;
    fin >> N >> M >> P >> L >> K;

    adj.resize(N + 1);
    for(int i = 1; i <= M; i++){
        ll a, b, cost;
        fin >> a >> b >> cost;

        adj[a].push_back({b, cost});
        adj[b].push_back({a, cost});

    }
    //cout << "hi" << endl;

    vector<vector<int>> skippy(N + 1);
    for(int i = 1; i <= N; i++){
        vector<bool> visited(N + 1);
        deque<ip> q{{i, 0}};
        visited[i] = true;

        while(!q.empty()){
            auto [node, step] = q.front(); q.pop_front();
            if(step >= L) continue; 

            for(auto neig : adj[node]){
                if(visited[neig.first]) continue;
                visited[neig.first] = 1;
                q.push_back({neig.first, step + 1});
                skippy[i].push_back(neig.first);
            }

        }

    }
    // for(int i = 1; i <= N; i++){
    //     cout << i << ": ";
    //     for(auto el : skippy[i]) cout << el << ' ';
    //     cout << '\n';
    // }

    vector<bool> vizitat(K*N + N + 1);
    vector<ll> dist(K*N + N + 1, (1LL<<20) * (1LL*INT_MAX));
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
        //if(topel.second == N) break;

        int factor = (topel.second - 1) / N;

        for(const auto& edge : adj[topel.second - factor*N]){
            ll nd = edge.second + topel.first;
            if(nd >= dist[edge.first + factor*N]) continue;
            dist[edge.first + factor*N] = nd;
            pq.push({nd, edge.first + factor*N});
        }
        if((topel.second - 1) / N < K){
            for(const auto edge : skippy[topel.second - N*factor]){
                ll nd = P + topel.first;
                if(nd >= dist[(factor + 1)*N + edge]) continue;
                dist[(factor + 1)*N + edge] = nd;
                pq.push({nd, (factor + 1)*N + edge});
            }
        }
        
    }

    ll ans = 999'999'999'999'999'999;

    for(int i = N; i <= K*N + N; i+=N){
        ans = min(dist[i], ans);
    } 
    fout << ans;
    fout << '\n';


    return 0;
}