#include <bits/stdc++.h>
#include <climits>
#include <cstddef>

using namespace std;

#define ll long long

ifstream fin("echidistant.in");
ofstream fout("echidistant.out");

bool intersectie(ll a, ll b, ll c, ll d){
    ll l = max(a, c);
    ll r = min(b, d);
    if(l <= r) return true;
    return false;
}

struct Nod{
    ll l;
    ll r;
    ll val;
    ll lazy;
    Nod* leftchild;
    Nod* rightchild;
};

void pushdown(Nod* v){
    ll tag = v->lazy;
    v->lazy = 0;
    v->val += tag;

    Nod* left = v->leftchild;
    Nod* right = v->rightchild;
    if(left != NULL){
        left->lazy += tag;
    }
    if(right != NULL){
        right->lazy += tag;
    }
}

ll query(Nod* v, ll ql, ll qr){
    pushdown(v);
    if(v->r < ql || qr < v->l) return LLONG_MIN;
    if(ql <= v->l && v->r <= qr){
        return v->val;
    }
    ll lans = LLONG_MIN;
    ll rans = LLONG_MIN;
    if(v->leftchild != NULL) 
        lans = query(v->leftchild, ql, qr);
    if(v->rightchild != NULL) 
        rans = query(v->rightchild, ql, qr);
    return max(lans, rans);
}

void update(Nod* v, ll ql, ll qr, ll val){
    pushdown(v);
    if(v->r < ql || qr < v->l) return;
    if(ql <= v->l && v->r <= qr){
        v->lazy += val;
        pushdown(v);
        return;
    }
    ll mid = (v->l + v->r)/2;
    if(intersectie(v->l, mid, ql, qr)){
        
    }

}


int main(){

    return 0;
}