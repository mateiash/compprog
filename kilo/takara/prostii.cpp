#include <bits/stdc++.h>
#include <climits>

using namespace std;

#define ll long long

ifstream fin("takara.in");
ofstream fout("takara.out");

ll N;

ll cost[5'005][5'005];
ll v[5'005];

ll log(ll x){
    ll r = 0;
    while(x > 0){
        r++;
        x /= 2;
    }
    return r;
}

void calc(ll l, ll r){
    ll len = r - l + 1;
    ll pos = l;
    for(ll step = 1LL << log(len); step > 0; step /= 2){
        if(pos + step + 2 > r) continue;
        if(cost[l][pos+step] <= cost[pos+step+2][r]){
            pos += step;
        }
    }
    ll p1 = pos+1; ll p2 = pos + 2;

    if(l < p1 && p1 < r){
        cost[l][r] = min(max
            (cost[l][p1 - 1], cost[p1 + 1][r]) + v[p1],
            cost[l][r]);
    }

    if(l < p2 && p2 < r){
        cost[l][r] = min(
            max(cost[l][p2 - 1], cost[p2 + 1][r]) + v[p2], 
            cost[l][r]);
    }

    cout << p1 << ' ' << p2 << '\n';

}

int main(){

    fin >> N;

    for(ll i = 1; i <= N; i++){
        fin >> v[i];
    }

    for(ll i = 1; i <= N; i++){
        cout << v[i] << ' ';
    } cout << "\n\n";

    for(ll l = 1; l <= N; l++){
        for(ll r = l; r <= N; r++){
            cost[l][r] = LLONG_MAX;
        }
    }

    for(ll k = 1; k <= N; k++){
        for(ll l = 1; l <= N - k + 1; l++){
            ll r = l + k - 1;
            if(k == 1) { 
                cost[l][r] = 0;
                // cout << cost[l][r] << ' ';
                continue;
            }
            cost[l][r] = min(
                v[l] + cost[l + 1][r],
                v[r] + cost[l][r - 1]
            );

            calc(l, r);
        
            // cout << cost[l][r] << ' ';
        }
        //  cout << '\n';
    }

    for(ll l = 1; l <= N; l++){
        for(ll r = l; r <= N; r++){
            cout << cost[l][r] << ' ';
        }
        cout << '\n';
    }

    

    return 0;
}