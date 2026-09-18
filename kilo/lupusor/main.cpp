#include <algorithm>
#include <bits/stdc++.h>

using namespace std;

#define ll long long

ifstream fin("lupusor.in");
ofstream fout("lupusor.out");

#define MOD 1'000'000'007
#define typshi 500'000'004

struct Nod {
    ll val;
    ll tag;
};

Nod segtree[1'600'005];

Nod merge(Nod a, Nod b){
    return {max(a.val, b.val), 0};
}

void pushdown(ll v, ll l, ll r){
    segtree[v].val += segtree[v].tag;
    if(l != r) {
        segtree[2*v].tag += segtree[v].tag;
        segtree[2*v + 1].tag += segtree[v].tag;
    }
    segtree[v].tag = 0;
}

void update(ll v, ll l, ll r, ll ql, ll qr, ll val){
    pushdown(v, l, r);
    if(r < ql || qr < l) return;
    if(ql <= l && r <= qr) {
        segtree[v].tag += val;
        pushdown(v, l, r);
        return;
    }
    ll mid = (l + r)/2;
    update(2*v, l, mid, ql, qr, val);
    update(2*v+1, mid + 1, r, ql, qr, val);
    segtree[v] = merge(
        segtree[2*v],
        segtree[2*v + 1]
    );
}

ll lsb(ll x) {
    return (-x) & x;
}

ll aib[400'005];
void aibupdate(ll pos, ll val){
    while(pos < 400'005){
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

struct Nod2 {
    ll val;
    ll tag;
};

Nod2 segtree2[1'600'005];

Nod2 merge2(Nod2 a, Nod2 b){
    return {(a.val + b.val) % MOD, 1};
}

void pushdown2(ll v, ll l, ll r){
    segtree2[v].val *= segtree2[v].tag;
    segtree2[v].val %= MOD;
    if(l != r) {
        segtree2[2*v].tag *= segtree2[v].tag;
        segtree2[2*v].tag %= MOD;
        segtree2[2*v + 1].tag *= segtree2[v].tag;
        segtree2[2*v + 1].tag %= MOD;
    }
    segtree2[v].tag = 1;
}

void update2(ll v, ll l, ll r, ll pos, ll val){
    pushdown2(v, l, r);
    if(pos < l || pos > r) return;
    if(l == r){
        segtree2[v] = {val, 1};
        return;
    }
    ll mid = (l + r) / 2;
    update2(2*v, l, mid, pos, val);
    update2(2*v + 1, mid + 1, r, pos, val);
    segtree2[v] = merge2(
        segtree2[2*v],
        segtree2[2*v + 1]
    );
}

void update2lenes(ll v, ll l, ll r, ll ql, ll qr, ll val){
    pushdown2(v, l, r);
    if(r < ql || qr < l) return;
    if(ql <= l && r <= qr) {
        segtree2[v].tag *= val;
        segtree2[v].tag %= MOD;
        pushdown2(v, l, r);
        return;
    }
    ll mid = (l + r)/2;
    update2lenes(2*v, l, mid, ql, qr, val);
    update2lenes(2*v+1, mid + 1, r, ql, qr, val);
    segtree2[v] = merge2(
        segtree2[2*v],
        segtree2[2*v + 1]
    );
}


typedef pair<ll, ll> ip;

int main(){

    ll C;
    fin >> C;

    ll N, M;
    fin >> N;

    vector<ip> cards(N + 1);
    for(int i = 1; i <= N; i++){
        fin >> cards[i].first;
    }

    for(int i = 1; i <= N; i++){
        fin >> cards[i].second;
    }

    if(C == 1){
        for(auto p : cards){
            if(p.first > p.second) continue;
            update(1, 1, 400'000, p.first, p.second - 1, 1);
        }

        if(segtree[1].val > 0) fout << N - segtree[1].val << '\n';
        else fout << "-1\n";

        fin >> M;
        for(int i = 1; i <= M; i++){
            int id, na, nb;
            fin >> id >> na >> nb;

            ip p = cards[id];
            if(p.first < p.second) 
                update(1, 1, 400'000, p.first, p.second - 1, -1);
            
            p = {na, nb};
            cards[id] = p;
            if(p.first < p.second) 
                update(1, 1, 400'000, p.first, p.second - 1, 1);
            
            if(segtree[1].val > 0) fout << N - segtree[1].val << '\n';
            else fout << "-1\n";
        
        }
        return 0;
    }
    
    for(int i = 1; i <= 1'600'000; i++) segtree2[i] = {0, 1};
    
    vector<ll> pow2(1'600'005);
    pow2[0] = 1;
    
    for(int i = 1; i <= 1'600'000; i++){
        pow2[i] = pow2[i - 1] * 2 % MOD;
    }

    for(int i = 1; i <= N; i++){
        if(cards[i].first > cards[i].second) {
            continue;
        }

        aibupdate(cards[i].first, 1);
        aibupdate(cards[i].second, -1);

    }

    for(int i = 1; i <= N; i++){
        if(cards[i].first > cards[i].second) {
            continue;
        }

        update2(1, 1, 400'000, cards[i].first, 
            1 * pow2[aibquery(cards[i].first) - 1]);

    }

    fout << segtree2[1].val << '\n';

    
    fin >> M;
    for(int i = 1; i <= M; i++){
        int id, na, nb;
        fin >> id >> na >> nb;

        ip p = cards[id];
        if(p.first < p.second){
            update2lenes(1, 1, 400'000, p.first, p.second, typshi);
            update2(1, 1, 400'000, p.first, 0);
            aibupdate(p.first, -1);
            aibupdate(p.second, 1);
        } 
        p = {na, nb};
        cards[id] = p;
        if(p.first < p.second) {
            update2lenes(1, 1, 400'000, p.first, p.second, 2);
            update2(1, 1, 400'000, p.first, pow2[aibquery(p.first)]);
            aibupdate(p.first, 1);
            aibupdate(p.second, -1);
        } 

        fout << segtree2[1].val << '\n';
        
    }

    return 0;
}