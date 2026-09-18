#include <bits/stdc++.h>

using namespace std;

#define ll long long

ifstream fin("regate.in");
ofstream fout("regate.out");

typedef pair<ll, ll> ip;

int N, M;

ll vcost[200'005];
vector<ll> ecost;

vector<vector<ip>> adj;

ll depth[400'005];
ll lowcut[400'005];

vector<pair<ip, ll>> bustedge;
vector<bool> cut;

void tarjan(int v, int p, int d){
    depth[v] = d;
    lowcut[v] = d;
    d++;
    for(auto cp : adj[v]){
        ll c = cp.first;
        ll id = cp.second;
        if(c == p) continue;
        if(depth[c] == 0){
            tarjan(c, v, d);
            lowcut[v] = min(lowcut[v], lowcut[c]);
            if(lowcut[c] > depth[v]){
                bustedge.push_back({{c, v}, id});
                cut[id] = true;
            }
        } else {
            lowcut[v] = min(lowcut[v], depth[c]);
        }
    }
}

#define DSU_SIZE 800'005

int dsu[DSU_SIZE];
int dsusize[DSU_SIZE];

int find_set(int x){
    if(dsu[x] == x) return x;
    dsu[x] = find_set(dsu[x]);
    return dsu[x];
}

void unite(int a, int b){
    int x = find_set(a);
    int y = find_set(b);

    if(x == y) return;
    
    // if(dsusize[x] > dsusize[y]){
    //     swap(x, y);
    // }

    dsu[x] = y;
    dsusize[y] += dsusize[x];
}

vector<ll> component;
vector<vector<ll>> listecomp;
void compresare(int v, int p, int val){
    component[v] = val;
    listecomp[val].push_back(v);
    for(auto cp : adj[v]){
        ll c = cp.first;
        ll id = cp.second;
        if(cut[id]) continue;
        if(c == p || component[c]) continue;
        compresare(c, v, val);
    }
}

ll comp;

vector<vector<int>> children;
vector<ll> propagare;
vector<ll> marimi;

ll cursum = 0;
vector<ll> ans;
void dfs(int v){
    cursum += propagare[v];
    for(auto c : children[v]){
        dfs(c);
    }
    if(children[v].empty()){
        for(auto el : listecomp[v]){
            if(el <= N) continue;
            ans[el - N] = cursum - vcost[el - N];
        }
    }
    cursum -= propagare[v];

}


int main(){

    for(int i = 1; i < DSU_SIZE; i++){
        dsu[i] = i;
        dsusize[i] = 1;
    }

    fin >> N >> M;

    for(int i = 1; i <= N; i++){
        fin >> vcost[i];
    }

    adj.resize(2*N + 1);


    for(int i = 0; i < M; i++){
        ll a, b; fin >> a >> b;
        adj[a].push_back({b, i});
        adj[b].push_back({a, i});
        cut.push_back(0);
        ll r; fin >> r;
        ecost.push_back(r);
    }

    for(int i = 1; i <= N; i++){
        adj[i].push_back({i + N, M - 1 + i});
        cut.push_back(0);
        ecost.push_back(vcost[i]);
    }
    
    tarjan(1, -1, 1);
    // for(auto el : bustedge){
    //     //cout << el.first <<  ' ' << el.second << '\n';
    // }


    component.resize(2*N + 1, 0);
    listecomp.push_back({});

    comp = 1;
    for(int i = 1; i <= 2*N; i++){
        listecomp.push_back({});
        if(component[i]) continue;
        compresare(i, -1, comp);
        comp++;
    }
    comp--;

    vector<pair<ll, pair<ll, ll>>> sorted;
    for(auto edge : bustedge){
        ip e = edge.first;
        ll id = edge.second;
        if(component[e.first] == component[e.second]) continue;
        sorted.push_back({ecost[id],
             {component[e.first], component[e.second]}});
        
    } 
    sort(sorted.begin(), sorted.end());
    reverse(sorted.begin(), sorted.end());

    children.resize(2*comp, {});
    propagare.resize(2*comp, 0);
    marimi.resize(2*comp,0);

    for(int i = 1; i <= comp; i++){
        if(listecomp[i][0] > N) continue;
        marimi[i] = listecomp[i].size();
    }

    int enode = comp + 1;
    for(auto e : sorted){
        ip edge = e.second;
        children[enode].push_back(find_set(edge.first));
        children[enode].push_back(find_set(edge.second));

        propagare[find_set(edge.first)] = marimi[find_set(edge.second)] * e.first;
        propagare[find_set(edge.second)] = marimi[find_set(edge.first)] * e.first;

        marimi[enode] = marimi[find_set(edge.first)] + 
            marimi[find_set(edge.second)];

        unite(edge.first, enode);
        unite(edge.second, enode);

        enode++;
        
    }
    enode--;

    ans.resize(N + 1);
    dfs(enode);
    for(int i = 1; i <= N; i++){
        fout << ans[i] << '\n';
    } //cout << '\n';


    return 0;
}