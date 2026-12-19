#include <algorithm>
#include <bits/stdc++.h>

using namespace std;

#define ll long long

ifstream fin("intervale-platite.in");
ofstream fout("intervale-platite.out");

const ll MOD = 1'000'000'007;

int main(){

    ll n;
    fin >> n;

    vector<pair<pair<ll, ll>, ll>> intervale;
    for(ll i = 1; i <= n; i++){
        ll l, r, c;
        fin >> l >> r >> c;
        intervale.push_back({{r, l}, c});
    }

    sort(intervale.begin(), intervale.end());

    vector<pair<ll, ll>> maxis = {{0, 1}};
    vector<ll> inds = {0};
    vector<ll> sp = {1};

    map<ll, ll> scaderi;
    scaderi[0] = 0;

    for(auto p : intervale){
        auto [r, l] = p.first;
        auto c = p.second;

        auto it = lower_bound(inds.begin(), inds.end(), l);
        it--;

        ll ind = it - inds.begin();

        pair<ll, ll> rez = {maxis[ind].first + c, (MOD + sp[ind] - scaderi[maxis[ind].first]) % MOD};
        // cout << "rez: " << rez.first << ' ' << rez.second << '\n';
        if(rez.first > maxis.back().first){
            if(inds.back() == r){
                maxis.pop_back();
                maxis.push_back(rez);
                sp.back() = (sp[sp.size() - 2] + rez.second) % MOD;
            } else {
                maxis.push_back(rez);
                inds.push_back(r);
                sp.push_back((sp.back() + rez.second) % MOD);
            }
            scaderi[rez.first] = sp[sp.size() - 2] % MOD;

        } else if (rez.first == maxis.back().first){
            if(inds.back() == r){
                maxis.back().second += rez.second;
                maxis.back().second %= MOD;
                sp.back() += rez.second;
                sp.back() %= MOD;
            } else {
                maxis.push_back(rez);
                inds.push_back(r);
                sp.push_back((sp.back() + rez.second) % MOD);
            }
        }

        // int j = 0;
        // for(auto el :  maxis){
        //     cout << el.first << ' ' << el.second << ' ' << sp[j] << '\n';
        //     j++;
        // }

        // cout << '\n';
        // for(auto el :  scaderi){
        //     cout << el.first << ": " << el.second << '\n';
        // }

        // cout << "===\n";

    }

    
    ll ans = maxis.back().first;
    fout << maxis.back().first << ' ';

    ll ways = 0;
    for(auto el : maxis){
        if(el.first == ans) ways += el.second;
        ways %= MOD;
    } fout << ways << '\n';


    return 0;
}