#include <bits/stdc++.h>

using namespace std;

#define ll long long

ifstream fin("graba.in");
ofstream fout("graba.out");

int main(){

    int N, M;
    fin >> N >> M;
    
    vector<
        map<int, 
            map<int, set<int>>
            >
    > graf(N + 1);

    vector<vector<int>> query(M);
    vector<int> r(M);

    for(int q = 0; q < M; q++){
        query[q].push_back(0);
        for(int i = 1; i <= N; i++){
            query[q].push_back(0);
            fin >> query[q].back();
        }
        fin >> r[q];
    }

    set<
        pair<int, int>
    > free;

    for(int q = 0; q < M; q++){
        for(int i = 1; i <= N; i++){
            graf[i][query[q][i]] [r[q]].insert(q);
            if(graf[i][query[q][i]].size() == 1){
                free.insert({i, query[q][i]});
            } else {
                free.erase({i, query[q][i]});
            }
        }
    }

    set<int> done;

    while((ll)done.size() < M){
        if(free.empty()){
            fout.close();
            fout.open("graba.out");
            fout << "-1\n";
            return 0;
        }

        pair<int, int> p = *free.begin();
        free.erase(p);

        int result = graf[p.first][p.second].begin()->first;
        fout << p.first << ' ' << p.second << ' ' << result << '\n';
        vector<int> v;
        for(auto el : graf[p.first][p.second].begin()->second){
            v.push_back(el);
            done.insert(el);
        }

        for(int q : v){
            for(int i = 1; i <= N; i++){
                graf[i][query[q][i]] [result].erase(q);
                if(graf[i][query[q][i]] [result].empty()){
                    graf[i][query[q][i]].erase(result);
                }

                if(graf[i][query[q][i]].size() == 1){
                    free.insert({i, query[q][i]});
                } else {
                    free.erase({i, query[q][i]});
                }

            }
        }


    }

    return 0;
}