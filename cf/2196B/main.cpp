#include <bits/stdc++.h>
#include <cmath>
#include <ios>

#define ll long long
#define ull unsigned long long

using namespace std;

ll a[200'005];

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    for(int cer = 0; cer < t; cer++){
        ll n; cin >> n;

        ll b = ceil(sqrt(n));

        for(ll i = 1; i <= n; i++){
            cin >> a[i];           
        }

        ll ans = 0;
        for(ll i = 1; i <= n; i++){
            ll el = a[i];
            if(el < b){
                for(ll j = 1; j < b && i + el*j <= n; j++){
                    if(el*j == a[i]*a[i + el*j]) {
                        ans++;
                        //cout << i << ' ' << i + el * j << '\n';
                    }
                }
                continue;
            }

            for(ll j = i % el; j <= n; j+=el){
                if(abs(i-j) == el*a[j]){
                    ans++;
                    //cout << i << ' ' << j << '\n';
                }
            }

        }

        cout << ans << '\n';
    }

    return 0;
}
