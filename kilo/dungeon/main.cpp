#include <bits/stdc++.h>

using namespace std;

#define ll long long

ifstream fin("dungeon.in");
ofstream fout("dungeon.out");

vector<int> matchingarb;
vector<int> matchingrosu;

vector<vector<int>> adj;

bool bust = 0;

bool dfs(int v, int p){
    int unmatched = 0;
    int unmv = -1;
    for(auto c : adj[v]){
        if(c == p) continue;
        if(dfs(c, v)){
            unmv = c;
            unmatched++;
        }
        if(bust) return 1;
    }
    if(unmatched == 0){
        return 1;
    } else if (unmatched == 1){
        matchingarb[unmv] = v;
        matchingarb[v] = unmv;
        return 0;
    } else {
        bust = true;
        return 1;
    }
}

int main(){
    int T;
    fin >> T;

    for(int cer = 0; cer < T; cer++){
        bust = 0;
        int N;
        fin >> N;

        matchingarb.clear();
        matchingarb.resize(2*N + 1);
        
        matchingrosu.clear();
        matchingrosu.resize(2*N + 1);

        adj.clear(); adj.resize(2*N + 1);

        for(int i = 1; i <= N - 1; i++){
            int a, b;
            fin >> a >> b;

            adj[a].push_back(b);
            adj[b].push_back(a);
        }

        for(int i = 1; i <= N; i++){
            int a, b;
            fin >> a >> b;
            matchingrosu[a] = b;
            matchingrosu[b] = a;

        }

        cout << '\n';

        dfs(1, -1);
        if(bust) {
            cout << "bust 1" << '\n';
            bust = 0;
        }

        dfs(5, -1);
        if(bust) {
            cout << "bust 5" << '\n';
            bust = 0;
        }

        cout << '\n';



    }


    return 0;
}