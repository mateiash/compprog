#include <bits/stdc++.h>

#define ll long long
#define ull unsigned long long

using namespace std;

int n, m;

vector<vector<int>> adj;
vector<vector<int>> adj2;

vector<int> componenta;
vector<bool> ciclate;

int comp = 0;
void dfs(int v){
    componenta[v] = comp;
    for(auto c : adj[v]){
        if(componenta[c] != 0) continue;
        dfs(c);
    }
}

vector<int> culoare;
// 0 alb 1 gri 2 negru
void marcel(int v){
    culoare[v]++;
    int corespondent = (v - 1) % n + 1;
    if(ciclate[componenta[corespondent]]) return;
    for(auto c : adj2[v]){
        if(culoare[c] == 0){
            marcel(c);
        } else if (culoare[c] == 1){
            ciclate[componenta[corespondent]] = true;
        }
    }
    culoare[v]++;
}

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    for(int cer = 0; cer < t; cer++){
        cin >> n >> m;

        adj.clear();
        adj2.clear();

        adj.resize(n + 1);
        adj2.resize(2*n + 1);

        componenta.clear();
        componenta.resize(n + 1);

        for(int i = 1; i <= m; i++){
            int a, b, c;
            cin >> a >> b >> c;

            adj[a].push_back(b);
            adj[b].push_back(a);
        
            if(c == 1){
                adj2[a + n].push_back(b);
                adj2[b + n].push_back(a);
            } else {
                adj2[a].push_back(b + n);
                adj2[b].push_back(a + n);
            }

        }

        comp = 0;
        for(int i = 1; i <= n; i++){
            if(componenta[i] != 0) continue;
            comp++;
            dfs(i);
        }

        // for(int i = 1; i <= n; i++){
        //     cout << componenta[i] << ' ';
        // } cout << '\n';
        // cout.flush();

        ciclate.clear();
        ciclate.resize(n + 1);

        culoare.clear();
        culoare.resize(2*n + 1);

        for(int i = 1; i <= 2*n; i++){
            if(culoare[i] != 0) continue;
            marcel(i);
        }

        ll ans = 0;

        for(int i = 1; i <= comp; i++){
            if(ciclate[i]) ans++;
        }
        cout << ans << '\n';

    }

    return 0;
}
