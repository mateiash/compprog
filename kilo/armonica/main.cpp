#pragma GCC optimize "Ofast"
#include <bits/stdc++.h>

using namespace std;

#define ll long long

ifstream fin("armonica.in");
ofstream fout("armonica.out");

ll divv[2*100'005];
ll divs2[2*100'005];

ll ans1[1'000'005];
ll ans2[1'000'005];

int main(){
    ll b;
    fin >> b;

    ll divpnt = 0;
    for(ll d = 1; d * d <= b; d++){
        if(b % d != 0) continue;
        divv[divpnt] = d;
        divpnt++;
        if(b / d != d) {
            divv[divpnt] = b / d;
            divpnt++;
        }
    }

    // for(auto el : div) cout << el << ' ';
    // cout << '\n';

    ll cnt = 0;
    ll d2pnt = 0;

    for(int i = 0; i < divpnt; i++){
        ll cd = divv[i];
        d2pnt = 0;
        for(ll d = 1; d * d <= cd; d++){
            if(cd % d != 0) continue;
            divs2[d2pnt] = d;
            d2pnt++;
            if(cd / d != d) {
                divs2[d2pnt] = (cd / d);
                d2pnt++;
            }
        }
        for(int j = 0; j < d2pnt; j++){
            ll c = divs2[j];
            ll d = cd / c;
            if(d == 0 || c == 0) continue;
            if(gcd(c, d) != 1) continue;
            
            if(b*(c + d)/cd % 2 == 0){
                ll g = b*(c + d)/cd/2;
                ans1[cnt] = g*c;
                ans2[cnt] = g*d;
                cnt++;
            }

        }
    }
    
    fout << cnt << '\n';
    for(int i = 0; i < cnt; i++){
        fout << ans1[i] << ' ' << ans2[i] << '\n';
    }

    return 0;
}