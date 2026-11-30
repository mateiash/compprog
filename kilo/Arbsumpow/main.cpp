#include <bits/stdc++.h>

using namespace std;

#define ll long long

const ll MOD = 1'000'000'007;

ll fact[11] = {
    1, 1, 2, 6, 24, 120, 720, 5040,
    40320, 362880, 3628800
};

ll invfact[11] = {
    1, 1, 500000004, 166666668, 41666667,
    808333339, 301388891, 900198419,
    487524805, 831947206, 283194722
};

ll nck(ll n, ll k){
    return (
        fact[n] *
        invfact[k] % MOD *
        invfact[n - k] % MOD
    ) % MOD;
}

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

ll N, P;

ll v[100'005];
ll p[100'005];

vector<vector<ll>> children;

ll rez[10][100'005];

void dfs(ll nod){
    for(auto c : children[nod]){
        dfs(c);
    }

    // cout << nod << " dfs\n";
    for(ll i = 0; i <= P; i++){
        rez[i][nod] = fastexp(v[nod], i);
    }

    // for(ll j = 0; j <= P; j++){
    //     cout << rez[j][nod] << ' ';
    // } cout << '\n';
    
    for(auto c : children[nod]){
        for(int i = P; i >= 0; i--){
            ll ans = 0;
            for(int j = i; j >= 0; j--){
                ans = (ans +
                    nck(i, j)*rez[i - j][nod]%MOD*rez[j][c] %MOD
                ) % MOD;
            }
            rez[i][nod] += ans;
            rez[i][nod] %= MOD;
        }
        // for(int j = 0; j <= P; j++){
        //     cout << rez[j][nod] << ' ';
        // } cout << '\n';
    }
}


int main(){

    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> N >> P;
    children.resize(N + 1);
    for(int i = 1; i <= N; i++){
        cin >> v[i];
    }

    for(int i = 2; i <= N; i++){
        int el; cin >> el;
        children[el].push_back(i);
        p[i] = el;
    }

    dfs(1);

    ll ans = 0;
    for(int i = 1; i <= N; i++){
        //cout << i << ": ";
        ans = ans + rez[P][i];
        ans %= MOD;
        // for(int j = 0; j <= P; j++){
        //     cout << rez[j][i] << ' ';
        // } cout << '\n';
    }

    cout << ans << '\n';
    //cout << fastexp(v[6], 2) << " syaa\n";
    return 0;
}