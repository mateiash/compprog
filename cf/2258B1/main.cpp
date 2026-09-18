#include <algorithm>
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

        vector<ll> a;
        map<ll, ll> frq;

        for(int i = 1; i <= n; i++){
            ll el;
            cin >> el;
            a.push_back(el);
            frq[el]++;
        }

        sort(a.begin(), a.end());

        ll ans = 0;
        for(int i = 1; i <= m; i++){
            ll el = i;
            ans = max(ans,
                a.end() - lower_bound(a.begin(), a.end(), el) +
                frq[2*el]);
        }

        cout << ans << '\n';
    }

    return 0;
}
