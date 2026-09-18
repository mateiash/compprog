#include <bits/stdc++.h>

#define ll long long
#define ull unsigned long long

#define MOD 998'244'353

using namespace std;

ll fact[1'000'005];
ll invfact[1'000'005];

ll fastexp(ll a, ll e){
    ll r = 1;
    while(e){
        if(e & 1) {
            r = r*a % MOD;
        }

        e >>= 1;

        a = a*a % MOD;
    }

    return r;
}

ll snb(ll s, ll b){
    return (
        fact[s + b] *
        invfact[s] % MOD *
        invfact[b] % MOD
    );
}

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    fact[0]= 1;
    for(int i = 1; i <= 1'000'000; i++){
        fact[i] = fact[i - 1] * i % MOD;
    }

    invfact[1'000'000] = fastexp(fact[1'000'000], MOD - 2);
    for(int i = 1'000'000 - 1; i >= 0; i--){
        invfact[i] = invfact[i + 1] * (i + 1) % MOD;
    }  
    
    int t;
    cin >> t;

    for(int cer = 0; cer < t; cer++){
        ll n; cin >> n;
        
        string s;
        cin >> s;

        int last = s[0] - '0';
        int lasts = 1;

        s.push_back('2');

        ll stars[2] = {0, 0};
        ll bars[2] = {0, 0};

        for(int i = 1; i < (ll) s.size(); i++){
            int curr = s[i] - '0';

            if(curr != last) {
                stars[last] += lasts - 1;
                bars[last]++;
                lasts = 1;
            } else lasts++;

            last = curr;
        }

        // cout << "stars: " << stars[0] << ' ' << stars[1] << '\n';
        // cout << "bars: " << bars[0] << ' ' << bars[1] << '\n';

        cout << snb(stars[0], max(0LL, bars[0] - 1)) *
            snb(stars[1], max(0LL, bars[1] - 1)) % MOD << '\n';
        
    }

    return 0;
}
