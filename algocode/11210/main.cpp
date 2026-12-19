#include <bits/stdc++.h>
using namespace std;

ifstream fin("muchii-sterse.in");
ofstream fout("muchii-sterse.out");

int dsu[300'005];
int dsusize[300'005];

int findset(int a){
    if(dsu[a] == a) return a;
    dsu[a] = findset(dsu[a]);
    return dsu[a];
}

void mergeset(int a, int b){
    int x = findset(a);
    int y = findset(b);

    if(dsusize[y] > dsusize[x]){
        swap(x, y);
    }

    dsu[y] = x;
    dsusize[x] += dsusize[y];
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n, m, q;
    fin >> n >> m >> q;

    for(int i = 1; i <= n; i++){
        dsu[i] = i;
        dsusize[i] = 1;
    }

    vector<pair<int, int>> muchii = {{0, 0}};
    vector<bool> dezactivate = {0};
    for(int i = 1; i <= m; i++){
        int a, b;
        fin >> a >> b;
        dezactivate.push_back(0);
        muchii.push_back({a, b});
    }

    vector<pair<int, pair<int, int>>> ops;
    for(int i = 1; i <= q; i++){
        int typ; fin >> typ;
        if(typ == 1){
            int e; fin >> e;
            ops.push_back({1, {e, 0}});
            dezactivate[e] = 1;
        } else {
            int a, b;
            fin >> a >> b;
            ops.push_back({2, {a, b}});
        }
    }

    for(int i = 1; i <= m; i++){
        if(dezactivate[i]) continue;
        mergeset(muchii[i].first, muchii[i].second);
    }

    vector<string> ans;
    while(ops.empty() == false){
        int typ = ops.back().first;
        if(typ == 1){
            mergeset(
                muchii[ops.back().second.first].first, 
                muchii[ops.back().second.first].second); 
        } else {
            if(findset(ops.back().second.first) == findset(ops.back().second.second)){
                ans.push_back("DA\n");
            } else ans.push_back("NU\n");
        }
    }

    reverse(ans.begin(), ans.end());
    for(auto el : ans){
        fout << el;
    }

    return 0;
}