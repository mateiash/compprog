#include <algorithm>
#include <bits/stdc++.h>

using namespace std;

#define ll long long

const ll MOD = 1'000'000'007;

ll N;

ll ciur[200'005];
ll a[200'005];

ll fastexp(ll a, ll e){
    ll r = 1;
    while(e){
        if(e & 1){
            r = r * a % MOD;
        }

        a = a * a % MOD;

        e >>= 1;

    }
    return r;
}

ll product(ll k){
    ll r = 1;

    ll last = 1;
    ll m = 2;
    
    while(last != N + 1){
        ll ind = lower_bound(a + 1, a + N + 1, k*m) - a;

        r = r * fastexp(m - 1, ind - last) % MOD;

        last = ind;
        m++;
    }

    return r;
}

ll mobius(ll n){
    if(n == 1) return 1;
    ll r = 1;
    ll cnt = 0;
    ll initn = n;
    while(n > 1){
        cnt++;
        if(initn % (ciur[n]*ciur[n]) == 0) r = 0;
        n = n/ciur[n];
    }
    return r*((1-(cnt%2))*2 - 1);
}

int main(){

    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    for(ll i = 2; i <= 200'000; i++){
        if(ciur[i]) continue;
        for(ll j = 2*i; j <= 200'000; j+=i){
            if(ciur[j] == 0) ciur[j] = i; 
        }
        ciur[i] = i;
    }

    cin >> N;
    
    ll minval = 99999999999;
    for(int i = 1; i <= N; i++){
        cin >> a[i];
        minval = min(minval, a[i]);
    }

    sort(a + 1, a + 1 + N);

    ll ans = 0;
    for(int i = 1; i <= minval; i++){
        // cout << i << '\n';
        // cout.flush();
        // cout << "mobius: " << mobius(i) << '\n';
        // cout.flush();
        // cout << product(i) << ";\n";
        // cout.flush();
        ans = MOD + ans + mobius(i)*product(i);
        ans %= MOD;
    }

    cout << ans << '\n';

    return 0;
}