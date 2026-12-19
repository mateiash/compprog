#include <bits/stdc++.h>

using namespace std;

#define ll long long

const ll SZMAX = 300'005;

ll lsb(ll x){
    return (-x) & x;
}

typedef pair<ll, ll> ip;

ll aib[SZMAX + 5];
ip aint[4*SZMAX + 5];

void update(ll pos, ll val){
    while(pos < SZMAX){
        aib[pos] += val;
        pos += lsb(pos);
    }
}

ll query(ll pos){
    ll r = 0;
    while(pos){
        r += aib[pos];
        pos -= lsb(pos);
    }
    return r;
}


ip marcel(ip a, ip b){
    return {
        min(a.first, b.first),
        max(a.second, b.second)
    };
}

void update(ll v, ll l, ll r, ll pos, ip val){
    if(pos < l || r < pos) return;
    if(l == r){
        aint[v] = val;
        return;
    }
    ll mid = (l + r)/2;
    update(2*v, l, mid, pos, val);
    update(2*v + 1, mid + 1, r, pos, val);
    aint[v] = 
        marcel(aint[2*v], aint[2*v + 1]);
}

ip query(ll v, ll l, ll r, ll ql, ll qr){
    if(r < ql || qr < l) return {LLONG_MAX, LLONG_MIN};
    if(ql <= l && r <= qr){
        return aint[v];
    }
    ll mid = (l + r) /2;
    return 
        marcel(
            query(2*v, l, mid, ql, qr),
            query(2*v + 1, mid + 1, r, ql, qr)
        );  
}

ll cb0(ll val){
    ll pos = 0;
    ll v = 0;
    for(ll step = 1 << 20; step > 0; step = step/=2){
        if(pos + step >= SZMAX) continue;
        if(v + (lsb(pos + step) - aib[pos + step]) <= val){
            v += (lsb(pos + step) - aib[pos + step]);
            pos += step;
        }
    }
    return pos;
}

ll N, K, Q;

ll a[SZMAX];

void calculeaza(){

    // cout << "salut" << endl;

    ll leftend = 0;
    ll rightend = N + 1;

    // for(int i = 1; i <= N; i++){
    //     cout << query(i) - query(i - 1) << ' ';
    // } cout << '\n';


    ll ones = query(N);
    ll zeroes = N - ones;
    leftend = min(N, cb0(0));
    rightend = max(1LL, cb0(zeroes - 1)) + 2;

    // cout << leftend << ' ' << rightend << '\n';

    ll len = rightend - 1 - leftend;

    if(leftend == N){
        cout << "0 ";
        return;
    }

    if(len <= K) {
        cout << "1 ";
        return;
    }

    ll extra = len - K;

    ll minleft = LLONG_MAX;
    ll maxleft = LLONG_MIN;

    ll minright = LLONG_MAX;
    ll maxright = LLONG_MIN;

    ip ptleft = query(1, 1, N, leftend + 1, leftend + extra);
    minleft = ptleft.first;
    maxleft = ptleft.second;

    ip ptright = query(1, 1, N, rightend - extra, rightend - 1);
    minright = ptright.first;
    maxright = ptright.second;

    if(minright > leftend + extra){
        cout << "2 ";
        return;
    }

    
    if(maxleft < rightend - extra){
        cout << "2 ";
        return;
    }

    cout << "3 ";
}


int main(){

    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);


    cin >> N >> K >> Q;

    for(int i = 1; i <= N; i++){
        cin >> a[i];
        a[i]++;
    }

    // cout << "hei" << endl;
 
    for(int i = 1; i <= N; i++){
        update(1, 1, N, i, {a[i], a[i]});
        // cout << "aint" << endl;
        if(a[i] == i){
            update(i, 1);
        } 
        // cout << "aib" << endl;
    }


    calculeaza(); // cout << '\n';

    for(int i = 1; i <= Q; i++){
        ll k, l;
        cin >> k >> l;
        k++;
        l++;

        ll ak = a[k]; 
        ll al = a[l];

        if(ak == k) update(k, -1);
        if(al == l) update(l, -1);

        a[k] = al;
        a[l] = ak;

        if(a[k] == k) update(k, +1);
        if(a[l] == l) update(l, +1);

        update(1, 1, N, k, {a[k], a[k]});
        update(1, 1, N, l, {a[l], a[l]});

        //swap(a[k], a[l]);
        calculeaza(); // cout << '\n';
    }
    cout << '\n';

    return 0;
}