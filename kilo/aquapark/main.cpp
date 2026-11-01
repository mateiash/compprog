#include <algorithm>
#include <bits/stdc++.h>
#include <utility>

using namespace std;

#define ll long long

ifstream fin("aquapark.in");
ofstream fout("aquapark.out");

typedef pair<int, int> ip;

#define MOD 666013

int dsu[100'005];
int dsusize[100'005];

int dsufind(int a){
    if(dsu[a] == a) return a;
    dsu[a] = dsufind(dsu[a]);
    return dsu[a];
}

void dsuunion(int a, int b){
    int x = dsufind(a);
    int y = dsufind(b);
    if(x == y) return;
    if(dsusize[x] > dsusize[y]){
        swap(x, y);
    }

    dsu[x] = y;
    dsusize[y] += dsusize[x];
}


ll lsb(ll x) {
    return (-x) & x;
}

ll aib[100'005];

void aibupdate(ll pos, ll val){
    while(pos < 100'005){
        aib[pos] += val;
        pos += lsb(pos);
    }
}

ll aibquery(ll pos){
    ll r = 0;
    while(pos){
        r += aib[pos];
        pos -= lsb(pos);
    }
    return r;
}


int main(){

    for(int i = 1; i <= 100'000; i++){
        dsu[i] = i;
        dsusize[i] = 1;
    }

    int c, n, m;
    fin >> c >> n >> m;

    vector<ip> intervale;
    set<ip> msig;

    for(int i = 0; i < m; i++){
        int a, b;
        fin >> a >> b;

        intervale.push_back({min(a, b), max(a, b)});
        msig.insert({intervale.back().first, i});
        aibupdate(intervale.back().first, 1);
    }

    vector<int> assign(m, -1);


    vector<pair<ip, int>> vreausasortez;
    int ind = 0;
    for(auto [f, s] : intervale){
        vreausasortez.push_back({{s, -f}, ind}); ind++;
    }

    sort(vreausasortez.begin(), vreausasortez.end());

    for(int i = 0; i < m; i++){
        int ind = vreausasortez[i].second;
        
    }


    stack<int> stiva;
    for(int i = 0; i < m; i++){
        int ind = vreausasortez[i].second;
        ip curr;
        if(!stiva.empty()){
            curr = intervale[stiva.top()];
        }
        while(!stiva.empty() && curr.second > intervale[ind].first){
            //cout << curr.first << ' ' << curr.second << ' '; cout.flush();
            if(curr.first < intervale[ind].first){
                aibupdate(intervale[ind].first, -1);
                intervale[ind].first = curr.first;
                aibupdate(intervale[ind].first, +1);
                dsuunion(stiva.top(), ind);
                //cout.flush();
            } else {
                if(
                    aibquery(curr.second - 1) - aibquery(curr.first) > 0
                ) {
                    dsuunion(stiva.top(), ind);
                }
            }

            aibupdate(curr.first, -1);
            stiva.pop();
            if(!stiva.empty())
                curr = intervale[stiva.top()];
        }
        //cout << endl;
        stiva.push(ind);
    }

    set<int> conex;
    for(int i = 0; i < m; i++){
        // cout << i << ": ";
        // cout << dsufind(i) << '\n';
        conex.insert(dsufind(i));
    }

    ll cnt = 1;
    for(int i = 1; i <= (ll) conex.size(); i++){
        cnt = cnt * 2 % MOD;
    }

    fout << cnt << '\n';
    

    return 0;
}