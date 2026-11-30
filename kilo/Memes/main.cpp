#include <bits/stdc++.h>

using namespace std;

#define ll long long

ll const MOD = 1'000'000'007;

ifstream fin("memes.in");
ofstream fout("memes.out");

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

const ll FACT_SIZE = 20'002;

ll fact[FACT_SIZE + 5];
ll invfact[FACT_SIZE + 5];

ll nCk(ll n, ll k){
    return (
        fact[n] *
        invfact[k] % MOD *
        invfact[n - k] % MOD
    );
}

int main(){
    int N;
    fin >> N;

    fact[0] = 1;
    for(ll i = 1; i <= FACT_SIZE; i++){
        fact[i] = fact[i - 1] * i % MOD;
    }

    invfact[FACT_SIZE] = fastexp(fact[FACT_SIZE], MOD - 2);

    for(ll i = FACT_SIZE - 1; i >= 0; i--){
        invfact[i] = invfact[i + 1] * (i + 1) % MOD; 
    }

    vector<int> d;
    vector<int> last;
    vector<int> lastbyval(N + 1, -2);

    int lastel = 0;
    for(int i = 1; i <= N; i++){
        int el; fin >> el;
        if(el != lastel){
            last.push_back(lastbyval[el]);
            lastbyval[el] = d.size();
            lastel = el;
            d.push_back(el);
        }
    }

    vector<ll> skibididpsp0(d.size()+5, 0);
    vector<ll> skibididpsp1(d.size()+5, 0);
    for(int i = 0; i <= (ll)d.size(); i++){
        skibididpsp0[i] = 1;
    }
    
    ll ans = 0;

    for(ll dn = 1; dn <=(ll) d.size(); dn++){
        //cout << dn << " d\n";
        for(int capat = 1; capat <= (ll)d.size(); capat++){
            skibididpsp1[capat] = skibididpsp1[capat - 1]; 
            ll subs = 0;
            if(last[capat - 1] + 1 >= 0)
                subs = skibididpsp0[last[capat - 1] + 1];
            skibididpsp1[capat] += (MOD + skibididpsp0[capat-1] - 
                subs) % MOD;
            skibididpsp1[capat] %= MOD;
        }
        
        ll mul = 0;
        
            mul = (mul + skibididpsp1[d.size()]) % MOD;
        
        ans += nCk(dn - 1 + N - dn, dn - 1) * 
            mul   
            % MOD;

        ans %= MOD;

        skibididpsp0 = skibididpsp1;
        skibididpsp1.clear();
        skibididpsp1.resize(d.size() + 5, 0);

    }

    fout << ans << '\n';

    

    return 0;
}