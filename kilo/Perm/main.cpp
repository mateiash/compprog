#include <bits/stdc++.h>

using namespace std;

#define ll long long

ifstream fin("perm.in");
ofstream fout("perm.out");

int a[300'005];
bool vis[300'005];
int apartenenta[300'005];
int pos[300'005];
int cicfr[300'005];
vector<set<int>> ocupate;

vector<vector<int>> ciclii;
vector<vector<bool>> cicliisetati;

int p[300'005];

int constexpr aibsize = 300'005;
int lsb(int x) { return x & (-x);};

int aib1[aibsize + 1];
int aib2[aibsize + 1];

void update(int aib[], int pos, int val){
    while(pos <= aibsize){
        aib[pos]+=val;
        pos += lsb(pos);
    }
}

int query(int aib[], int pos){
    int r = 0;
    while(pos > 0){
        r += aib[pos];
        pos -= lsb(pos);
    }
    return r;
}

int maxto[300'005];
int minto[300'005];
int inv[300'005];

int main(){
    int N, Q;
    fin >> N >> Q;

    ocupate.resize(N + 1);

    for(int i = 1; i <= N; i++){
        fin >> a[i];
    }

    for(int i = 1; i <= N; i++){
        if(vis[i]) continue;
        ciclii.push_back({});
        cicliisetati.push_back({});
        ciclii.back().push_back(a[i]);
        
        cicliisetati.back().push_back(0);
        int where = ciclii.back().back();
        p[where] = a[where];
        while(where!=i){
            ciclii.back().push_back(a[where]);
            cicliisetati.back().push_back(0);
            vis[where] = 1;
            where = a[where];
            p[where] = a[where];
        }
    }

    for(int i = 1; i <= N; i++){
        inv[p[i]] = i;
    }

    // for(int i = 1; i <= N; i++){
    //     cout << p[i] << ' ';
    // } cout << '\n';

    fill(maxto + 1, maxto + 1 + N, -1);
    fill(minto + 1, minto + 1 + N, -1);
    vector<pair<int, int>> minmax;

    for(int i = 0; i < (ll)ciclii.size(); i++){
        int mmax = 0;
        int mmin = 999'999'999;
        for(int j = 0; j < (ll)ciclii[i].size(); j++){
            apartenenta[ciclii[i][j]] = i;
            pos[ciclii[i][j]] = j;
            mmax = max(mmax, ciclii[i][j]);
            mmin = min(mmin, ciclii[i][j]);
        } 
        maxto[mmax] = i;
        minto[mmin] = i;
        minmax.push_back({mmin, mmax});
    }

    typedef pair<int, int> ip;

    vector<vector<ip>> queries(N + 1);
    vector<vector<ip>> queriesR(N + 1);
    vector<int> anses;
    
    for(int q = 0; q < Q; q++){
        int l, r;
        fin >> l >> r;

        queries[l].push_back({r, q});
        queriesR[r].push_back({l, q});
        anses.push_back(0);
    }

    for(int i = 1; i <= N; i++){
        if(maxto[i] == -1) continue;
        update(aib1, i, 1);
    }

    vector<int> lantur(Q, 0);
    
    for(int l = 1; l <= N; l++){

        for(auto [r, id] : queries[l]){
            int cicincl = query(aib1, r);
            int lanturi = query(aib2, r) - query(aib2, l - 1);
        
            lantur[id] = lanturi;
            anses[id] = cicincl + lanturi;
        }

        update(aib2, inv[l], 1);

        if(minto[l] == -1) continue;
        update(aib1, minmax[minto[l]].second, -1);

    }

    fill(aib2 + 1, aib2 + N + 3, 0);
    for(int r = N; r >= 1; r--){
        for(auto [l,  id] : queriesR[r]){
            anses[id] += query(aib2, r) - query(aib2, l - 1);
            lantur[id] += query(aib2, r) - query(aib2, l - 1);
            
        }
        update(aib2, inv[r], 1);

    }

    for(int i = 0; i < Q; i++){
        anses[i] -= lantur[i] == 0;
    }

    for(auto el : anses){
        fout << el << '\n';
    }

    return 0;
}