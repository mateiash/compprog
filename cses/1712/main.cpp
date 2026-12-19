#include <bits/stdc++.h>
#include <ios>

#define ll long long

using namespace std;

const ll MOD = 1'000'000'007;

ll fastexp(ll a, ll e, ll m){
    ll r = 1;
    while(e){
        if(e & 1){
            r = r * a % m;
        }
        e = e/2;
        a = a * a % m;
    }
    return r;
}

int main(){

    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    for(int cer = 0; cer < t; cer++){
        ll a, b, c;
        cin >> a >> b >> c;
    
        cout << fastexp(a,
            fastexp(b, c, MOD - 1),
            MOD) << '\n';

    }

    
    return 0;
}