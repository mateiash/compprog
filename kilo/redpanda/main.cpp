#include <bits/stdc++.h>

using namespace std;

#define ll long long

ifstream fin("redpanda.in");
ofstream fout("redpanda.out");

int N, K;

vector<set<int>> adj;

int adancime[300'005];
int Ksus[300'005];
int admax[300'005];
int parinte[300'005];

set<pair<int, int>, greater<pair<int, int>>> trim;

deque<int> q;
void dfs(int v, int p){
    q.push_back(v);
    parinte[v] = p;
    adancime[v] = adancime[p] + 1;
    admax[v] = adancime[v];
    if((ll)q.size() > K){
        Ksus[v] = q[q.size() - K + 1];
    }
    int children = 0;
    for(auto c : adj[v]){
        if(c == p) continue;
        dfs(c, v);
        admax[v] = max(admax[v], admax[c]);
        children++;
    }
    if(children == 0 && adancime[v] > K){
        trim.insert({adancime[v], v});
    }
    q.pop_back();
}

void dfs2(int v, int p){
    int chld = 0;
    for(auto c : adj[v]){
        if(c == p) continue;
        dfs2(c, v);
        chld++;
    }
    if(chld == 0){
        trim.erase({adancime[v], v});
    }
}

int main(){

    fin >> N >> K;

    adj.resize(N + 1);
    for(int i = 1; i <= N - 1; i++){
        int a, b;
        fin >> a >> b;
        adj[a].insert(b);
        adj[b].insert(a);
    }

    dfs(1, 0);

    vector<pair<int, int>> typeshi;

    int cnt = 5;

    while(!trim.empty()){
        // cnt--;
        // if(!cnt) break;
        int top = trim.begin()->second;

        //cout << "trimming from " << top << endl;

        int sink = Ksus[top];
        int cut = sink;

        int dist = 1;
        while(parinte[cut] != 1){
            if(dist > K -2) break;

            bool bust = false;
            for(auto c : adj[parinte[cut]]){
                if(c == cut || c == parinte[parinte[cut]]) continue;
                if(admax[c] - adancime[parinte[cut]] + dist > K - 2){
                    bust = true;
                    break;
                }
            }
            if(bust) break;

            cut = parinte[cut];
            dist++;
        }

        typeshi.push_back({sink, cut});
        adj[parinte[cut]].erase(cut);
        //cout << sink << ' ' << cut << '\n';
        dfs2(cut, parinte[cut]);

        int p = parinte[cut];
        if(p != 1 && adj[p].size() == 1 && adancime[p] > K)
            trim.insert({adancime[p], p});
    }

    fout << typeshi.size() << '\n';
    for(auto [a, b] : typeshi){
        fout << b << ' ' << parinte[b] << ' ';
        fout << a << ' ' << 1 << '\n';
    }

    return 0;
}