#pragma GCC optimize "Ofast"
#include <algorithm>
#include <bits/stdc++.h>
#include <climits>
#include <ios>
#include <vector>

using namespace std;

#define ll long long

// ifstream fin("piezisa.in");
// ofstream fout("piezisa.out");
// ofstream doubt("debug.out");

ll B;

struct qry{
    ll l;
    ll r;
    ll id;
};

bool operator<(const qry& a, const qry& b){
    if(a.l/B != b.l/B){
        return a.l/B < b.l/B;
    }
    return a.r > b.r;
}

ll aint[4*500'000 + 5];

void update(ll v, ll l, ll r, ll pos, ll val){
    if(pos < l || r < pos) return;
    if(l == r){
        aint[v] = val;
        return;
    }
    ll mid = (l + r)/2;

    update(2*v, l, mid, pos, val);
    update(2*v + 1, mid + 1, r, pos, val);
    aint[v] = min(aint[2*v], aint[2*v + 1]);
}

ll query(ll v, ll l, ll r, ll ql, ll qr){
    if(qr < l || r < ql) return LLONG_MAX;
    if(ql <= l && r <= qr){
        return aint[v];
    }
    
    ll mid = (l + r)/2;
    return min(
        query(2*v, l, mid, ql, qr),
        query(2*v + 1, mid + 1, r, ql, qr)
    );
}

ll N;
vector<ll> prefix;

ll ind = 0;
map<ll, vector<ll>> unq;
map<ll, ll> indexare;

ll l = 1;
ll r = 1;

void marcel(ll i){
    ll nr = prefix[i];

    bool bust = false;
    auto right = lower_bound(unq[nr].begin(), unq[nr].end(), r);
    if(right == unq[nr].end()) bust = true;
    auto left = lower_bound(unq[nr].begin(), unq[nr].end(), l);
    if(left == unq[nr].begin()) bust = true;

    if(bust) {
        update(1, 1, ind, indexare[nr], LLONG_MAX);
        return;
    }

    left--;
    update(1, 1, ind, indexare[nr], *right - *left);
}


int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> N;

    prefix.resize(N + 1, 0);
    
    for(int i = 1; i <= N; i++){
        ll el; cin >> el;
        prefix[i] = prefix[i - 1] ^ el;
    }
    
    for(int i = 0; i <= N; i++){
        unq[prefix[i]].push_back(i);
        if(indexare[prefix[i]] == 0){
            ind++;
            indexare[prefix[i]] = ind;
        }
    }

    B = sqrt(N);

    ll Q;
    cin >> Q;
    vector<qry> queries(Q);

    vector<ll> ans(Q);

    for(int i = 0; i < Q; i++){
        qry q;
        cin >> q.l;
        q.l++;
        cin >> q.r;
        q.r++;
        q.id = i;

        queries[i] = q;
    }

    sort(queries.begin(), queries.end());

    for(int i = 1; i <= ind; i++){
        update(1, 1, ind, i, LLONG_MAX);
    }

    if(unq[0].size() > 1){
        update(1, 1, ind, indexare[0], unq[0][1]);
    }

    for(auto q : queries){
        while(r < q.r){
            ll oldr = r;
            r++;
            marcel(oldr);
        }

        while(q.l < l){
            l--;
            marcel(l);
        }

        while(r > q.r){
            r--;
            marcel(r);
        }

        while(q.l > l){
            ll oldl = l;;
            l++;
            marcel(oldl);
        }

        if(aint[1] == LLONG_MAX) ans[q.id] = -1;
        else ans[q.id] = aint[1];

    }

    for(auto el : ans){
        cout << el << '\n';
    }


    return 0;
}