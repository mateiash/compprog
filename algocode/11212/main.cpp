#include <bits/stdc++.h>
#include <climits>

using namespace std;

#define ll long long

ifstream fin("primul-prag.in");
ofstream fout("primul-prag.out");

ll n, q;

ll segtree[4*300'005];
ll tags[4*300'005];

void pushdown(ll v, ll l, ll r){
    ll tag = tags[v];
    tags[v] = 0;
    segtree[v] = segtree[v] + tag;

    if(l == r) return;

    tags[2*v] += tag;
    tags[2*v + 1] += tag;
}

void update(ll v, ll l, ll r, ll ql, ll qr, ll val){
    pushdown(v, l, r);
    if(r < ql || qr < l) return;
    if(ql <= l && r <= qr){
        tags[v] += val;
        pushdown(v, l, r);
        return;
    }

    ll mid = (l + r) / 2;
    update(2*v, l, mid, ql, qr, val);
    update(2*v + 1, mid + 1, r, ql, qr, val);
    segtree[v] = max(segtree[2*v], segtree[2*v + 1]);
}

ll query(ll v, ll l, ll r, ll ql, ll qr){
    pushdown(v, l, r);
    if(r < ql || qr < l) return LLONG_MIN;
    if(ql <= l && r <= qr){
        return segtree[v];
    }

    ll mid = (l + r) / 2;
    return max(
        query(2*v, l, mid, ql, qr),
        query(2*v + 1, mid + 1, r, ql, qr)
    );
}

ll cb(ll l, ll r, ll x){
    ll pos = l - 1;
    for(ll step = 1LL << 19; step > 0; step /= 2){
        if(pos + step > r) continue;
        if(query(1, 1, n, l, pos + step) < x){
            pos += step;
        }
    }
    if(pos == r) return -1;
    return pos + 1;
}

int main(){

    fin >> n >> q;

    for(int i = 1; i <= n; i++){
        ll el; fin >> el;
        update(1, 1, n, i, i, el);
    }

    // for(int i = 1; i <= n; i++){
    //     cout << query(1, 1, n, i, i) << ' ';
    // } cout << '\n';

    for(int i = 1; i <= q; i++){
        ll t, l, r, x;
        fin >> t >> l >> r >> x;
        if(t == 1) {
            update(1, 1, n, l, r, x);
            continue;
        }
        fout << cb(l, r, x) << '\n';
    }

    return 0;
}