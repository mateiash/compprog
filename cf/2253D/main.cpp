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
        ll x, y;
        cin >> x >> y;

        ll nmax = sqrt(2*(x+y))+5;
        //cout << nmax << '\n';

        while(nmax*(nmax+1)/2 > x + y) nmax--;

        ll offset = x + y - (nmax*(nmax+1)/2);
        offset/=2;

        ll xp = x - offset;
        ll yp = y - offset;

        //cout << xp << ' ' << yp << " targ\n";
        vector<bool> ans(nmax + 1, 0);
        for(ll i = nmax; i >= 1; i--){
            if(i > xp) continue;
            ans[i] = 1;
            xp -= i;
        }

        reverse(++ans.begin(), ans.end());
        //cout << nmax << '\n';
        for(int i = 1; i <= nmax; i++){
            if(ans[i]) cout << 'X';
            else cout << 'Y';
        }
        cout << '\n';

    }

    return 0;
}
