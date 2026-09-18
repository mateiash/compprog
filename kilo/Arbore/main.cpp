#include <bits/stdc++.h>

using namespace std;

#define ll long long

ifstream fin("arbore.in");
ofstream fout("arbore.out");

struct Nod{
    ll suma;
    ll sumaponderi;
    ll sufix;
};

Nod segtree[800'005];

Nod merge(Nod a, Nod b){
    Nod r = {0, 0, 0};
    r.suma = a.suma + b.suma;
    r.sumaponderi = a.sumaponderi + b.sumaponderi;
    r.sufix = a.sufix + b.sufix + b.sumaponderi * a.suma;
    return r;
}

void update(int v, int l, int r, int val, int pos){
    if(pos < l && r < pos) return;
    if(l == r){
        segtree[v] = {
            val,
            val * pos,
            val + pos,
        };
        return;
    }
    int mid = (l + r)/2;
    update(2*v, l, mid, val, pos);
    update(2*v + 1, mid + 1, r, val, pos);
    segtree[v] = 
        merge(segtree[2*v], segtree[2*v + 1]);

}

const Nod QUERYRESET = {0, 0, 0};
Nod queryresult = QUERYRESET;
void query(int v, int l, int r, int ql, int qr){
    if(qr < l || r < ql) return;
    if(ql <= l && r <= qr){
        queryresult = merge(queryresult, segtree[v]);
    }
    int mid = (l + r)/2;
    query(2*v, l, mid, ql, qr);
    query(2*v + 1, mid + 1, r, ql, qr);
}


int main(){

    return 0;
}