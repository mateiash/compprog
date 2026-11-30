#pragma GCC optimize "Ofast"
#include <bits/stdc++.h>

using namespace std;

#define ll long long

ifstream fin("hipersimetrie.in");
ofstream fout("hipersimetrie.out");

#define MOD 1'000'000'007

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

typedef pair<ll, ll> ip;

const ll inv2 = MOD/2 + 1;

int main(){
    
    ll N;
    fin >> N;

    string K;
    fin >> K;

    ll i;
    for(i = K.size() - 1; i >= 0; i--){
        if(K[i] == '1') break;
    }

    K[i] = '0';

    for(i = i + 1; i < (ll) K.size(); i++){
        K[i] = '1';
    }

    ll ans = 0;

    ll cpN = N;
    vector<ll> coloanecheie;
    ll mul = 1;
    vector<ll> muls;
    while(cpN){
        if(cpN % 2){
            coloanecheie.push_back(cpN / 2 + 1);
            muls.push_back(mul);
        }
        mul = mul * ( 1 
            + fastexp(inv2, (cpN + 1)/2))% MOD;
        mul = mul * ( 1 + 
            + fastexp(inv2, N * ((cpN + 1)/2))

    ) % MOD;
        cpN /= 2;
    }

    coloanecheie.push_back(INT_MIN);
    vector<ll> qty = coloanecheie;

    // for(auto el : qty){
    //     cout << el << ' ';
    // } cout << '\n';
    // for(auto el : muls){
    //     cout << el << ' ';
    // } cout << '\n';
    // cout << '\n';
    

    ll point = 0;
    while(!K.empty()){
        
        ll r = qty[point];
        ll c = coloanecheie[point];

        // cout << r << ' ' << c << '\n';
        // cout.flush();
        ll mul = muls[point];
        ll width = coloanecheie[point]*2-1;
        qty[point]--;
        if(qty[point] < qty[point + 1]){
            point++;
        } else if (qty[point] >= qty[point + 1]){
            point = 0;
        }

        // for(auto el : qty){
        //     cout << el << ' ';
        // } cout << '\n';

        set<ip> pos;

        if(K.back() == '0') {
            K.pop_back();
            continue;
        }
        K.pop_back();

        
        pos.insert({r, c});
        pos.insert({r, width - c + 1});
        pos.insert({width - r + 1, c});
        pos.insert({width - r + 1, width - c + 1});

        pos.insert({c, r});
        pos.insert({c, width - r + 1});
        pos.insert({width - c + 1, r});
        pos.insert({width - c + 1, width - r + 1});
        // cout << r << ' ' << c << " l r\n";
        // for(auto [x, y] : pos){
        //     cout << '(';
        //     cout << x << ' ';
        //     cout << y << ") ";
        // } cout << '\n';

        ll sum = 0;
        for(auto [x, y] : pos){
            ll igpos = (x - 1)*N + y;
            sum = sum + fastexp(2, N*N - igpos);
            sum %= MOD;
        } 
        
        ans = ans + mul*sum;
        ans %= MOD;

    }

    fout << ans << '\n';

    return 0;
}