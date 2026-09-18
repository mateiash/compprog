#include <bits/stdc++.h>

#define ll long long
#define ull unsigned long long

using namespace std;

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    for(int cer = 0; cer < t; cer++){
        ll n, m;
        cin >> n >> m;

        map<ll, ll> frq;
        for(int i = 1; i <= n; i++){
            ll el; cin >> el;
            frq[el]++;
        }

        vector<ll> ans(m + 1, 0);

        vector<vector<ll>> prefixes(m + 1, {0});

        for(auto p : frq) {
            ll el = p.first;
            ll cnt = p.second;
            for(ll d = 1; d*d <= el; d++){
                if(el % d) continue;
                
            }
        }

    }

    return 0;
}
