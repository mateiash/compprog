#include <bits/stdc++.h>

#define ll long long
#define ull unsigned long long

using namespace std;

#define MOD 1'000'000'007

ll fact[100'005];
ll ifact[100'005];

ll nCk(ll n, ll k){
    return fact[n] * 
        ifact[n - k] % MOD *
        ifact[k] % MOD;
}

ll fastexp(ll a, ll e){
    ll r = 1;
    while(e){
        if(e & 1){
            r = r * a % MOD;
        }

        e >>= 1;

        a = a * a % MOD;
    }
    return r;
}

ll vals[100'005];

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    fact[0] = 1;
    for(int i = 1; i < 100'005; i++){
        fact[i] = fact[i - 1] * i % MOD;
    }

    ifact[100'004] = fastexp(fact[100'004], MOD - 2);
    for(int i = 100'003; i >= 0; i--){
        ifact[i] = ifact[i + 1] * (i + 1) % MOD;
    }

    int t;
    cin >> t;
    for(int cer = 0; cer < t; cer++){
        int n; 
        cin >> n;

        vector<ll> counts(32, 0);

        for(int i = 1; i <= n; i++){
            cin >> vals[i];
        }

        for(int i = n; i >= 1; i--){
            ll el = vals[i];
            for(int b = 0; b < 30; b++){
                ll bit = (el >> b) & 1;
                if(bit) {
                    counts[b] = i;
                }
            }

            if(el != 0){
                for(int j = 1; j <= i - 1; j++){
                    vals[j] = MOD + vals[j] - (nCk(i, j) * el) % MOD;
                    vals[j] %= MOD;
                }
            }
        }

        vector<ll> ans(n + 1, 0);
        for(int i = 1; i <= n; i++){
            for(int b = 0; b < 32; b++){
                if(counts[b] == 0) continue;
                counts[b]--;

                ans[i] += 1 << b;
            }
        }

        for(int i = 1; i <= n; i++){
            cout << ans[i] << ' ';
        } cout << '\n';
        

    }

    return 0;
}
