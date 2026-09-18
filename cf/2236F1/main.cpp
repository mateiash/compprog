#include <bits/stdc++.h>

#define ll long long
#define ull unsigned long long

using namespace std;

ll ciur[500'005];

#define MOD 1'000'000'007

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    ciur[1] = 1;
    for(int i = 2; i <= 500'000; i++){
        if(ciur[i]) continue;
        for(int j = i; j <= 500'000; j+=i){
            ciur[j] = i;
        }
    }
    for(int cer = 0; cer < t; cer++){
        ll n, x;
        cin >> n >> x;

        vector<ll> a;
        for(ll i = 1; i <= n; i++){
            ll el; cin >> el;
            a.push_back(el);
        }

        map<ll, ll> fact;
        for(auto el : a){
            //map<ll, ll> lfact;
            while(el > 1){
                fact[ciur[el]]++;
                el /= ciur[el];
            }

        }

        ll ans = 1;
        for(auto p : fact){
            ans += ans * p.second;
            ans %= MOD;
        }
        cout << ans << '\n';

    }

    return 0;
}
