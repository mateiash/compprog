#include <bits/stdc++.h>

using namespace std;

#define ll long long

ll ciur[1'000'005];

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    for(ll i = 2; i <= 1'000'000; i++){
        if(ciur[i] != 0) continue;
        for(ll j = i; j <= 1'000'000; j+=i){
            if(ciur[j] == 0) ciur[j] = i; 
            ciur[j] = min(ciur[j], i);
        }
    }

    // for(int i = 1; i <= 20; i++){
    //     cout << ciur[i] << '\n';
    // }

    ll n;
    cin >> n;

    vector<bool> div(1'000'005);

    ll ans = 0;
    for(int i = 1; i <= n; i++){
        ll el; cin >> el;

        vector<ll> eldiv = {1};
        while(el > 1){
            ll d = ciur[el];
            ll cnt = 0;
            while(ciur[el] == d){
                cnt++;
                el /= d;
            }
            ll sz = eldiv.size();

            ll term = 1;
            for(int k = 1; k <= cnt; k++){
                term *= d;
                for(int j = 0; j < sz; j++){
                    eldiv.push_back(eldiv[j]*term);
                }
            }
        }

        for(auto el : eldiv){
            if(div[el] == true) ans = max(ans, el);
        }
        for(auto el : eldiv){
            div[el] = 1;
        }

    }

    cout << ans << '\n';
    

}