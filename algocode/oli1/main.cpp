#include <bits/stdc++.h>
#include <deque>

using namespace std;

#define ll long long

ifstream fin("conexibab.in");
ofstream fout("conexibab.out");

vector<vector<ll>> adj;
vector<vector<ll>> radj;

vector<ll> visited;
ll pas = 0;
deque<ll> st;
void dfs(ll n, ll p){
    visited[n] = pas;
    for(auto c : adj[n]){
        if(p == c) continue;
        if(visited[c] != 0) continue;
        dfs(c, n);
    }
    st.push_back(n);
}

vector<ll> componenta;
vector<vector<ll>> componente;

void rdfs(ll n, ll p, ll comp){
    componenta[n] = comp;
    componente[comp].push_back(n);
    for(auto c : radj[n]){
        if(p == c) continue;
        if(componenta[c] != 0) continue;
        if(visited[c] != pas) continue;
        rdfs(c, n, comp);
    }
}

vector<vector<ll>> cadj;

typedef pair<ll, ll> ip;

vector<bool> inciclu;
void cdfs(int n, int p){
    visited[n] = true;
    for(auto c : cadj[n]){
        if(c == p) continue;

    }
}

int main(){
    ll C;
    ll N, M;
    fin >> C >> N >> M;

    adj.resize(N + 1);
    radj.resize(N + 1);
    visited.resize(N + 1);

    componenta.resize(N + 1);
    componente.push_back({});
    for(int i = 1; i <= M; i++){
        ll a, b;
        fin >> a >> b;
        adj[a].push_back(b);
        radj[b].push_back(a);
    }

    for(int i = 1; i <= N; i++){
        if(visited[i]) continue;
        st.clear();
        pas++;
        dfs(i, 0);

        // for(auto el : st){
        //     cout << el << ' ';
        // } cout << '\n';
        
        while(st.empty() == false){
            if(componenta[st.back()] != 0) {
                st.pop_back();
                continue;
            }
            componente.push_back({});
            rdfs(st.back(), 0, componente.size()-1);
            //cout << '\n';
        }
 
    }

    ll nrcomp = componente.size() - 1;
    for(auto v : componente){
        for(auto el : v){
            cout << el << ' ';
        }
        cout << '\n';
    }

    set<ip> muchii;

    for(int i = 1; i <= N; i++){
        for(auto c : adj[i]){
            ll a = componenta[i];
            ll b = componenta[b];
            if(a == b) continue;
            if(a > b) swap(a, b);

            muchii.insert({a, b});
        }
    }
    
    cadj.resize(nrcomp + 1);
    for(auto el : muchii){
        cadj[el.first].push_back(el.second);
        cadj[el.second].push_back(el.first);
    }
    
    st.clear();
    visited.clear();
    visited.resize(nrcomp + 1);

    return 0;
}