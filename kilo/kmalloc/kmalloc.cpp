#include <bits/stdc++.h>
#include "kmalloc.h"

using namespace std;

#define ll long long

typedef pair<ll, ll> ip;
ll N;

ll lsb(ll x){
    return x & (-x);
}

ll marcel(ll x){
    if(x == 0) return 0;
    ll r = -1;
    while(x > 0){
        r++;
        x/=2;
    }
    return r;
}

vector<vector<ip>> bits(64);

void add(ll len, ll l){
    ll cplen = len;
    while(cplen > 0){
        bits[marcel(lsb(cplen))].push_back({len, l});
        cplen -= lsb(cplen);
    }
}

void remove(ip el){
    for(ll i = 0; i <= 63; i+=1){
        if(bits[i].empty()) continue;
        if(bits[i].back() == el)
            bits[i].pop_back();
    }
}

void init(ll N, int P, vector<ip> intervals){
    ::N = N;

    ll start = 0;
    for(auto [l, r] : intervals){
        ll len = l - start;
        add(len, start);
        start = r + 1;
    }
    ll len = N - start;
    add(len, start);

    for(ll i = 0; i <= 63; i+=1){
        sort(bits[i].begin(), bits[i].end());
        reverse(bits[i].begin(), bits[i].end());
    }

}

ll kmalloc(int siz){
    ll len = 1LL << siz;
    
    for(int i = siz; i < 64; i++){
        if(bits[i].empty()) continue;
        auto el = bits[i].back();

        //ip nou = {el.first - len, el.second + len};
        remove(el);
        if(el.first - len > 0)
            add(el.first - len, el.second + len);
        return el.second;
    }
    return -1;
}