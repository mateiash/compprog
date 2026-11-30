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

const ll FACT_SIZE = 25'000;

ll fact[FACT_SIZE + 5];
ll invfact[FACT_SIZE + 5];

ll nCk(ll n, ll k){
    return (
        fact[n] *
        invfact[k] % MOD *
        invfact[n - k] % MOD
    );
}

ll skibididp[10'005][10'005][2];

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
    vector<int> lastbyval(N + 1, -1);

    ll distinctcnt = 0;

    int lastel = 0;
    for(int i = 1; i <= N; i++){
        int el; fin >> el;
        if(el != lastel){
            if(lastbyval[el] == -1) distinctcnt++;
            last.push_back(lastbyval[el]);
            lastbyval[el] = d.size();
            lastel = el;
            d.push_back(el);
        }
    }

    cout << distinctcnt << '\n';
    for(auto el : d){
        cout << el << ' ';
    } cout << '\n';
    for(auto el : last){
        cout << el << ' ';
    } cout << '\n';

    for(ll i = 0; i <= d.size(); i++){
        skibididp[i][0][0] = 1;
        //skibididp[0][i][0] = 1;
    }

    for(int pos = 1; pos <= d.size(); pos++){
        for(int chosen = 1; chosen <= pos; chosen++){            
            if(last[pos - 1] == -1){
                skibididp[pos][chosen][0] = 
                    (skibididp[pos-1][chosen][0] + skibididp[pos-1][chosen][1]) % MOD; 
                skibididp[pos][chosen][1] = 
                    (skibididp[pos-1][chosen - 1][0] + skibididp[pos-1][chosen-1][1]) % MOD;
                continue;
            }

            skibididp[pos][chosen][0] = 
                (skibididp[pos-1][chosen][0] + skibididp[pos-1][chosen][1]) % MOD;
            skibididp[pos][chosen][1] =
                (skibididp[last[pos - 1] + 1][chosen-1][0] + 
                    2*MOD + skibididp[pos - 1][chosen-1][0] +
                    skibididp[pos - 1][chosen-1][1] - skibididp[last[pos - 1] + 1][chosen-1][1] - skibididp[last[pos - 1] + 1][chosen-1][0]
                ) % MOD;
        }
    }

    for(int pos = 0; pos <= 5; pos++){
        for(int chosen = 0; chosen <= 5; chosen++){
            cout << skibididp[pos][chosen][0] + skibididp[pos][chosen][1] << ' ';
        } cout << '\n';
    }

    ll ans = 0;

    for(ll dn = 1; dn <= d.size(); dn++){
        cout << dn << " d\n";
        ans += nCk(dn - 1 + N - dn, dn - 1) * 
            (skibididp[d.size()][dn][0] + skibididp[d.size()][dn][1])   
            % MOD;
        cout << nCk(dn - 1 + N - dn, dn - 1) << ' ';
        cout << (skibididp[d.size()][dn][0] + skibididp[d.size()][dn][1]) << ' ';
        cout << nCk(dn - 1 + N - dn, dn - 1) * 
            (skibididp[d.size()][dn][0] + skibididp[d.size()][dn][1])   
            % MOD << '\n';
        ans %= MOD;
    }

    fout << ans << '\n';

    

    return 0;
}