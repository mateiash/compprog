#include <bits/stdc++.h>

using namespace std;

#define ll long long

ifstream fin("oracol.in");
ofstream fout("oracol.out");

int dsu[1'005];
int dsusize[1'005];

int find(int a){
    if(dsu[a] == a){
        return a;
    }
    dsu[a] = find(dsu[a]);
    return dsu[a];
}

void uni(int a, int b){
    int x = find(a);
    int y = find(b);

    if(x == y) return;

    if(dsusize[x] > dsusize[y]){
        swap(x, y);
    }

    dsu[x] = y;
    dsusize[y] += dsusize[x];
}


int main(){

    int N;
    fin >> N;

    for(int i = 0; i <= N; i++){
        dsu[i] = i;
        dsusize[i] = 1;
    }


    vector<
        pair<ll,
            pair<ll, ll>
        >
    > edges;

    for(int i = 0; i < N; i++){
        for(int j = i + 1; j <= N; j++){
            int cost;
            fin >> cost;
            edges.push_back({cost, {i, j}});
        }
    }

    sort(edges.begin(), edges.end());

    ll ans = 0;
    for(auto edges : edges){
        if(find(edges.second.first) == 
            find(edges.second.second)){
                continue;
        }

        ans += edges.first;
        uni(edges.second.first, edges.second.second);

    }

    fout << ans << '\n';

    return 0;
}