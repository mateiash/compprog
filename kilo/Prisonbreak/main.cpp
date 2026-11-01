#include <bits/stdc++.h>

using namespace std;

#define ll long long
#define PRETTY_BIG (LLONG_MAX/2 - 67)
#define MOD 666'013

ifstream fin("prisonbreak.in");
ofstream fout("prisonbreak.out");

int main(){
    int N, M;
    fin >> N >> M;

    vector<int> culori(N + 1);
    for(int i = 2; i <= N - 1; i++){
        fin >> culori[i];
    }

    vector<map<int, vector<int>>> adj;
    adj.resize(N + 1);
    vector<map<int, int>> adjw;
    adjw.resize(N + 1);


    for(int i = 1; i <= M; i++){
        int a, b, c;
        fin >> a >> b >> c;

        //cout << a << ' ' << b << '\n';
        adj[a][culori[b]].push_back(b);
        adj[b][culori[a]].push_back(a);

        adjw[a][b] = c;
        adjw[b][a] = c;

    }

    typedef pair<ll, ll> ip;

    priority_queue
        <pair<ll, ip>, vector<pair<ll,ip>>, greater<pair<int, ip>>> pq;
    vector<map<ll, ll>> distante(N + 1);
    vector<map<ll, bool>> relaxare(N + 1);

    vector<map<ll, ll>> moduri(N + 1);
    vector<map<ll, ip>> parents(N + 1);

    for(auto [v, c] : adjw[1]){
        relaxare[1][culori[v]] = true;
        distante[v][0] = c;
        moduri[v][0] = 1;
        parents[v][0] = {1, 0};
        pq.push({c, {v, 0}});
    }

    ll ans = LLONG_MAX/2 - 67;

    while(!pq.empty()){
        auto top = pq.top();
        pq.pop();

        ll nod = top.second.first;
        ll provenienta = top.second.second;

        //cout << nod << " coming from a " << provenienta << '\n';

        if(relaxare[nod][provenienta] == true) {
            continue;
        }
        relaxare[nod][provenienta] = true;
        
        bool conend = 0;
        for(auto v : adj[nod][0]){
            if(v == N)
                conend = 1;
        }
        if(conend){
            ll distnou = distante[nod][provenienta] + adjw[nod][N];
            if(distante[N].find(culori[nod])
            != distante[N].end()){
                if(distante[N][culori[nod]] == distnou){
                    moduri[N][culori[nod]] += moduri[nod][provenienta];
                    moduri[N][culori[nod]] %= MOD;
                }
                if(distante[N][culori[nod]] > distnou){
                    moduri[N][culori[nod]] = moduri[nod][provenienta];
                    ip ind = {N, culori[nod]};
                    parents[N][culori[nod]] = {nod, provenienta};
                    distante[N][culori[nod]] = distnou;

                }
            } else {
                moduri[N][culori[nod]] = moduri[nod][provenienta];
                    parents[N][culori[nod]] = {nod, provenienta};
                distante[N][culori[nod]] = distnou;
            }

        }
        
        if(provenienta != 0){
            for(auto v : adj[nod][provenienta]){
                if(v == 1) continue;
                //cout << v << ' ' << culori[nod] << '\n';
                ll distnou = distante[nod][provenienta] + adjw[nod][v];
                if(distante[v].find(culori[nod])
                != distante[v].end()){
                    if(distante[v][culori[nod]] == distnou){
                        moduri[v][culori[nod]] += moduri[nod][provenienta];
                        moduri[v][culori[nod]] %= MOD;
                    }
                    if(distante[v][culori[nod]] > distnou){
                        moduri[v][culori[nod]] = moduri[nod][provenienta];
                        distante[v][culori[nod]] = distnou;
                        parents[v][culori[nod]] = {nod, provenienta};
                        pq.push({distnou, {v, culori[nod]}});
                    }
                } else {
                    moduri[v][culori[nod]] = moduri[nod][provenienta];
                        parents[v][culori[nod]] = {nod, provenienta};
                    distante[v][culori[nod]] = distnou;
                    pq.push({distnou, {v, culori[nod]}});
                }
            }
            for(auto v : adj[nod][culori[nod]]){
                if(v == 1) continue;
                //cout << v << ' ' << provenienta << '\n';
                ll distnou = distante[nod][provenienta] + adjw[nod][v];
                if(distante[v].find(provenienta)
                != distante[v].end()){
                    if(distante[v][provenienta] == distnou){
                        moduri[v][provenienta] += moduri[nod][provenienta];
                        moduri[v][provenienta] %= MOD;
                    }
                    if(distante[v][provenienta] > distnou){
                        moduri[v][provenienta] = moduri[nod][provenienta];
                        distante[v][provenienta] = distnou;
                        parents[v][provenienta] = {nod, provenienta};
                        pq.push({distnou, {v, provenienta}});
                    }
                    
                } else {
                    distante[v][provenienta] = distnou;
                        parents[v][provenienta] = {nod, provenienta};
                    moduri[v][provenienta] = moduri[nod][provenienta];
                    pq.push({distnou, {v, provenienta}});
                }
            }
            continue;

        }


        for(auto [cadj, vecini] : adj[nod]){
            ll from = 0;
            if(cadj != culori[nod]) from = culori[nod];
            for(auto v : vecini){
                if(v == 1 || v == N) continue;
                //cout << v << ' ' << from << '\n';
                ll distnou = distante[nod][provenienta] + adjw[nod][v];
                if(distante[v].find(from)
                != distante[v].end()){
                    if(distante[v][from] == distnou){
                        moduri[v][from] += moduri[nod][provenienta];
                        moduri[v][from] %= MOD;
                    }
                    if(distante[v][from] > distnou){
                        distante[v][from] = distnou;
                        moduri[v][from] = moduri[nod][provenienta];
                        parents[v][from] = {nod, provenienta};
                        pq.push({distnou, {v, from}});
                    }
                    
                } else {
                    distante[v][from] = distnou;
                    moduri[v][from] = moduri[nod][provenienta];
                        parents[v][from] = {nod, provenienta};
                    //cout << "setting " << v << ' ' << from << '\n';
                    pq.push({distnou, {v, from}});
                }
            }
        }

    }

    for(auto [c, val] : distante[N]){
        //cout << c << ' ' << val << '\n';
        ans = min(ans, val);
    }

    ip node;
    ll ans2 = 0;
    for(auto [c, val] : moduri[N]){
        if(distante[N][c] == ans){
            node = {N, c};
            ans2 = ans2 + val;
            ans2 %= MOD;
        }
    }

    // for(int i = 1; i <= N; i++){
    //     cout << "nod " << i << '\n';
    //     for(auto igbro : parents[i]){
    //         cout << igbro.first << ": ";
    //         cout << igbro.second.first << ' ' << igbro.second.second << '\n';
    //     }
    // }

    vector<int> sol{N};
    while(node.first != 1){
        node = parents[node.first][node.second];
        sol.push_back(node.first);
        // if(node.first)
        //     cout << node.first << endl;
    }

    fout << ans << '\n';
    fout << ans2 << '\n';

    reverse(sol.begin(), sol.end());
    fout << sol.size() << '\n';
    for(auto el : sol){
        fout << el << ' ';
    } fout << '\n';

    return 0;
}
