#include <bits/stdc++.h>

using namespace std;

#define ll long long

ifstream fin("poligon.in");
ofstream fout("poligon.out");

typedef pair<double, double> dp;
typedef pair<int, int> ip;

double dist(dp a, dp b){
    return sqrt(
        (a.first - b.first)*(a.first - b.first) +
        (a.second - b.second)*(a.second - b.second)
    );
}

double graph[10'005][10'005];

vector<ip> ops;

int main(){

    int p;
    fin >> p;

    int T;
    fin >> T;

    for(int cer = 0; cer < T; cer++){
        int N; 
        fin >> N;

        vector<dp> v = {{0, 0}};
        
        for(int i = 1; i <= N; i++){
            double x, y;
            fin >> x >> y;
            v.push_back({x, y});
        }

        for(int i = 1; i <= N; i++){
            for(int j = 1; j <= N; j++){
                if(j == i) continue;
                graph[i][j] = dist(v[i], v[j]);
            }
        }

        double ans = 0;
        
        vector<bool> visited(N + 1, 0);
        vector<dp> key(N + 1, {INT_MAX - 1000, -1});
        
        key[0] = {INT_MAX, -1}; key[1] = {0, 0};

        set<ip> operatii;

        vector<int> mergeinto(N + 1, 0);

        for(int i = 0; i < N; i++){
            int id = 0; double val = INT_MAX;
            for(int j = 1; j <= N; j++){
                if(visited[j]) continue;
                if(key[j].first <= val){
                    id = j;
                    val = key[j].first;
                }
            }

            visited[id] = 1;
            operatii.insert({id, key[id].second});
            mergeinto[key[id].second]++;
            ans += key[id].first;

            for(int j = 1; j <= N; j++){
                key[j] = min(
                    key[j],
                    {graph[j][id], id}
                );
            }

        }

        if(p == 1){
            fout << setprecision(16);
            fout << ans << '\n'; //fout.flush();
            continue;
        }
        
        list<int> real;
        for(int i = 1; i <= N; i++){
            real.push_back(i);
        }

        auto it = real.begin();
        while(real.size() > 1){
            auto next = it;
            next++;
            if(next == real.end()) next = real.begin();

            if(operatii.count({*it, *next}) && mergeinto[*it] == 0){
                fout << *it << ' ' << *next << '\n';
                operatii.erase({*it, *next});
                mergeinto[*next]--;
                real.erase(it);
            }else if(operatii.count({*next, *it}) && mergeinto[*next] == 0){
                fout << *next << ' ' << *it << '\n';
                operatii.erase({*next, *it});
                mergeinto[*it]--;

                real.erase(next);
                next = it;
                next++;
                if(next == real.end()) next = real.begin();
            }
            //fout.flush();
            
            it = next;           
        }
    
    }

    return 0;
}