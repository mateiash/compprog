#include <bits/stdc++.h>

using namespace std;

#define ll long long

ifstream fin("sandor.in");
ofstream fout("sandor.out");

const ll SIZE = 800'000;

/*
struct tag{
    ll op;
    bool reset;
};

struct nod{
    ll val;
    tag t;
};

nod aint[4*SIZE + 5];

tag combine(tag a, tag b){
    tag t;
    if(a.reset == true){
        return a;
    }
    if(b.reset == true){
        t.reset = true;
        t.op = a.op + b.op;
        return t;
    }

    t.reset = false;
    t.op = a.op + b.op;
    return t;
}

void pushdown(ll v, ll l, ll r){
    tag t = aint[v].t;
    aint[v].t = {0, 0};

    if(l != r){
        aint[2*v].t = combine(t, aint[2*v].t);
        aint[2*v + 1].t = combine(t, aint[2*v + 1].t);
    }

    if(t.reset == true){
        aint[v].val = 0;
    }
    aint[v].val += t.op;

}

void update(ll v, ll l, ll r, ll ql, ll qr, tag upd){
    pushdown(v, l, r);
    if(r < ql || qr < l) return;
    if(ql <= l && r <= qr){
        aint[v].t = upd;
        pushdown(v, l, r);
        return;
    }
    ll mid = (l + r)/2;
    update(2*v, l, mid, ql, qr, upd);
    update(2*v + 1, mid + 1, r, ql, qr, upd);
    aint[v].val = aint[2*v].val + aint[2*v + 1].val;
}

ll query(ll v, ll l, ll r, ll ql, ll qr){
    pushdown(v, l, r);
    if(r < ql || qr < l) return 0;
    if(ql <= l && r <= qr){
        return aint[v].val;
    }
    ll mid = (l + r)/2;
    return (
        query(2*v, l, mid, ql, qr),
        query(2*v + 1, mid + 1, r, ql, qr)
    );
}
*/

ll aib[SIZE + 5];

ll lsb(ll x){
    return x & (-x);
}

ll update();

int main()
{
    ll T, N, G;
    fin >> T >> N >> G;
    vector<ll> a(N + 1);

    for(int i = 1; i <= N; i++){
        fin >> a[i];
    }

    ll noremovals = 0;
    vector<ll> removals(G + 1);
    for(int i = 1; i <= N; i++){
        if(noremovals + a[i] <= G){
            noremovals += a[i];
        }
    }
    

    return 0;
}
