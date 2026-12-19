#include <bits/stdc++.h>

using namespace std;

#define ll long long

const ll MOD = 1'000'000'007;

ll V[300'005];
ll E[300'005];

ll segtree[4*300'000 + 5];

void build(ll v, ll l, ll r){
    if(l == r){
        segtree[v] = V[l];
        return;
    }
    ll mid = (l + r)/2;
    build(2*v, l, mid);
    build(2*v + 1, mid + 1, r);
    segtree[v] = max(
        segtree[2*v], segtree[2*v + 1]
    );
}

ll query(ll v, ll l, ll r, ll ql, ll qr){
    if(r < ql || qr < l) return 0;
    if(ql <= l && r <= qr){
        return segtree[v];
    }
    ll mid = (l + r)/2;
    return max(
        query(2*v, l, mid, ql, qr),
        query(2*v + 1, mid + 1, r, ql, qr)
    );
}

typedef pair<ll, ll> ip;

// ofstream dout("debug.out");

int main(){

    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    ll N;
    cin >> N;

    ll res = 0;

    for(ll i = 1; i <= N; i++){
        cin >> V[i];
        res += V[i];
        res %= MOD;
    }
    build(1, 1, N);

    map<ll, vector<ll>> layers;

    for(ll i = 1; i <= N; i++){
        cin >> E[i];
        layers[E[i]].push_back(i);
    }


    for(auto [_, v] : layers){
        deque<pair<ip, ll>> ms;
        // dout << _ << '\n';
        for(int i = 1; i < (ll)v.size(); i++){
            ll val = query(1, 1, N, v[i-1], v[i]);
            ll contained = 1;
            ll ans = 0;
            while(ms.empty() == false && 
                ms.back().first.first <= val){
                
                contained += ms.back().first.second;
                ms.pop_back();           
            }
            if(!ms.empty())
                ans += ms.back().second;
            ans += contained * val;
            ans %= MOD;
            ms.push_back({{val, contained}, ans});
            res += ans;
            res %= MOD;
            // for(auto el : ms){
            //     dout << '(';
            //     dout << el.first.first << ' ';
            //     dout << el.first.second;
            //     dout << ") ";
            // } dout << '\n';

        }
        // dout << '\n';
    }

    cout << res << '\n';

    return 0;
}