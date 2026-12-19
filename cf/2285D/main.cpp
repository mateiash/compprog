#include <algorithm>
#include <bits/stdc++.h>
#include <ios>

#define ll long long
#define ull unsigned long long

using namespace std;

const ll MOD = 1'000'000'007;

ll a[200'005];

ll fastexp(ll a, ll e){
    ll r = 1;
    while(e > 0){
        if(e & 1){
            r = r * a % MOD;
        }
        e = e/2;
        a = a * a % MOD;
    }
    return r;
}

ll fact[200'005];
ll invfact[200'005];

ll nCk(ll n, ll k){
    if(k > n) return 0;
    return fact[n] * invfact[n - k] % MOD * invfact[k] % MOD;
}

typedef pair<ll, ll> ip;

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    fact[0] = 1;
    for(ll i = 1; i <= 200'004; i++){
        fact[i] = fact[i-1] * i % MOD;
    }

    invfact[200'004] = fastexp(fact[200'004], MOD - 2);
    for(ll i = 200'003; i >= 0; i--){
        invfact[i] = invfact[i + 1] * (i + 1) % MOD; 
    }

    // for(int i = 0; i <= 5; i++){
    //     cout << fact[i] << ' ';
    // } cout << '\n';
    // for(int i = 0; i <= 5; i++){
    //     cout << invfact[i] << ' ';
    // } cout << '\n';
    // cout.flush();
    int t;
    cin >> t;

    for(int cer = 0; cer < t; cer++){
        ll n, m, q;
        cin >> n >> m >> q;    
        
        for(int i = 1; i <= n; i++){
            cin >> a[i];
        }

        vector<ll> prefixe = {0};
        vector<ll> sufixe = {0};

        for(int j = 1; j <= n; j++){
            prefixe.push_back(prefixe.back() + a[j]);
        }

        for(int j = n; j >= 1; j--){
            sufixe.push_back(sufixe.back() + a[j]);
        }

        ll eq = 0;
        for(int j = 1; j <= n; j++){
            eq += (sufixe[j] == prefixe[j]);
        }

        // cout << eq << " eq\n";
        vector<ll> ans(q, eq);

        map<ll, vector<ip>> undo;
        map<ll, vector<ip>> ops;

        for(int i = 0; i < q; i++){
            ll pos, val;
            cin >> pos >> val;

            ll startprefix = pos;
            ll startsufix = n - pos + 1;

            if(startsufix < startprefix){
                swap(startprefix, startsufix);
                val = val * (-1);
            }

            undo[startprefix - 1].push_back({val, i});
            ops[startsufix - 1].push_back({val, i});

        }

        map<ll, ll> freq;
        for(int i = 1; i <= n; i++){
            ll loc = sufixe[i] - prefixe[i];
            freq[loc]++;

            for(auto query : undo[i]){
                ans[query.second] += freq[0];
                ans[query.second] -= freq[query.first];
            }
            for(auto query : ops[i]){
                ans[query.second] -= freq[0];
                ans[query.second] += freq[query.first];
            }

        }

        for(int i = 0; i < q; i++){
            ans[i] = nCk(ans[i] - 1, m - 1);
        }

        for(auto el : ans){
            cout << el << '\n';
        }

        cout << '\n';

    }

    return 0;
}
