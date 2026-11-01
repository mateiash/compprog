#include <algorithm>
#include <bits/stdc++.h>
#include <cstddef>

using namespace std;

#define ll long long

ifstream fin("linegraph.in");
ofstream fout("linegraph.out");

int N, M;
vector<vector<int>> cliques;

vector<vector<int>> adj;
vector<vector<bool>> mat;

vector<vector<bool>> matcl;

bool cooked = 0;

vector<vector<int>> nodecl;

void clicheaza(int n){
    //cout << n << ":\n";
    if(adj[n].size() == 0){
        cooked = 1;
        return;
    }
    int primul = adj[n].back();    
    vector<int> clica{n, primul};
    vector<bool> asimilat(N + 1, 0);
    asimilat[primul] = 1;

    int bad1 = matcl[n][primul];
    for(auto vecin : adj[n]){
        if(mat[vecin][primul]){ 
            clica.push_back(vecin);
            asimilat[vecin] = 1;
        }
    }

    // cout << "c1 ";
    // for(auto el : clica) cout << el << ' ';
    // cout << '\n';

    if(!bad1){
        for(auto el : clica){
            nodecl[el].push_back(cliques.size());
            for(auto elp : clica){
                if(el != elp) matcl[el][elp] = true;
            }
        }
        cliques.push_back(clica);
    }

    bool bad2 = 0; 
    vector<int> clica2{n};
    for(auto vecin : adj[n]){
        if(asimilat[vecin] == 0) {
            bad2 = matcl[n][vecin];
            clica2.push_back(vecin);
        }
    }

    // cout << "c2 ";
    // for(auto el : clica2) cout << el << ' ';
    // cout << '\n';

    

    if(bad2 == 0 && clica2.size() > 1){
        for(auto el : clica2){
            nodecl[el].push_back(cliques.size());
            for(auto elp : clica2){
                if(el != elp) matcl[el][elp] = true;
            }
        }
        //cout << "hello" << endl;
        cliques.push_back(clica2);
    }
}

typedef pair<int, int> ip;

vector<vector<int>> cladj;
deque<deque<int>> ptmuchii;
int toadd = 2;
vector<ip> edges;

void cliquedfs(int n, int p){
    int parent = ptmuchii.back().back();
    ptmuchii.back().pop_back();

    ptmuchii.push_back({});
    for(int i = 1; i <= (ll)cliques[n].size() - 1; i++){
        ptmuchii.back().push_back(toadd);
        edges.push_back({parent, toadd});
        toadd++;
    }

    for(auto c : cladj[n]){
        if(c == p) continue;
        cliquedfs(c, n);
    }

    ptmuchii.pop_back();
}

vector<bool> vizitat;
int vizitate = 0;

void dfs(int n){
    vizitate++;
    vizitat[n] = 1;
    for(auto c : adj[n]){
        if(vizitat[c]) continue;
        dfs(c);
    }
}

int main(){
    int t;
    fin >> t;

    for(int cer = 0; cer < t; cer++){
        fin >> N >> M;
        cooked = 0;
        cliques.clear();
        adj.clear();
        mat.clear();
        matcl.clear();

        adj.resize(N + 1);
        mat.resize(N+1, vector<bool>(N + 1, 0));
        matcl.resize(N+1, vector<bool>(N + 1, 0));

        nodecl.clear();
        nodecl.resize(N + 1);

        for(int i = 1; i <= M; i++){
            int a, b;
            fin >> a >> b;

            adj[a].push_back(b);
            adj[b].push_back(a);
            mat[a][b] = 1;
            mat[b][a] = 1;
        }

        vizitat.clear();
        vizitat.resize(N+ 1);
        vizitate = 0;
        dfs(1);

        if(vizitate != N) {
            fout << "NU\n\n";
            continue;
        }

        for(int i = 1; i <= N; i++){
            clicheaza(i);
        }
        int ind = 0;
        // for(auto v : cliques){
        //     cout << ind << ": ";
        //     for(auto el : v){
        //         cout << el << ' ';
        //     }
        //     cout << '\n';
        //     ind++;
        // }

        bool bad = 0;
        
        for(auto i = 1; i <= N; i++){
            if(nodecl[i].size() > 2) bad = 1;
        }
        
        int edg = M;
        for(auto clq : cliques){
            edg -= clq.size()*(clq.size()-1)/2;
            for(auto a : clq){
                for(auto b : clq){
                    if(a == b) continue;
                    if(!mat[a][b]) bad = 1;
                }
            }
        }

        if(edg != 0) bad = 1;
        if(bad){
            fout << "NU\n\n";
            continue;
        }
    
        cladj.clear();
        cladj.resize(cliques.size() + 1);


        int clqedges = 0;
        for(int i = 1; i <= N; i++){
            if(nodecl[i].size() >= 2){
                cladj[nodecl[i][0]].push_back(nodecl[i][1]);
                cladj[nodecl[i][1]].push_back(nodecl[i][0]);
                clqedges++;

                //cout << nodecl[i][0] << ' ' << nodecl[i][1] << '\n';

            }
        }

        if(cliques.empty()){
            fout << "DA\n";
            fout << 2 << '\n';
            fout << "1 2" << "\n\n";
            continue;
        }

        if(clqedges != cliques.size() - 1){
            fout << "NU\n\n";
            continue;
        }

        

        ptmuchii.clear();
        edges.clear();

        ptmuchii.push_back({});
        toadd = 2;
        for(int i = 2; i <= (ll)cliques[0].size() + 1; i++){
            ptmuchii.back().push_back(toadd);
            edges.push_back({1, toadd});
            toadd++;
        }

        for(auto c : cladj[0]){
            cliquedfs(c, 0);
        }


        fout << "DA\n";
        fout << edges.size() + 1 << '\n';
        for(auto [a, b] : edges){
            fout << a << ' ' << b << '\n';
        } fout << '\n';
        

    }
    
    return 0;
}

