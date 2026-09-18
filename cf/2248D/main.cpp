#include <bits/stdc++.h>

#define ll long long
#define ull unsigned long long

using namespace std;

int main(){
    int t;
    cin >> t;

    for(int cer = 0; cer < t; cer++){
        int n, q;
        cin >> n >> q;

        vector <ll> c00v = {0};
        vector <ll> c10v = {0};
        vector <ll> c01v = {0};
        vector <ll> c11v = {0};
        
        string a, b; cin >> a >> b;

        for(int i = 0; i < n; i++){
            int ca = a[i];
            int cb = b[i];

            c00v.push_back(c00v.back());
            c01v.push_back(c01v.back());
            c10v.push_back(c10v.back());
            c11v.push_back(c11v.back());

            if(ca == '0' && cb == '0'){
                c00v.back()++;
            } else if (ca == '1' && cb == '1'){
                c11v.back()++;
            } else if (ca == '0' && cb == '1') {
                c01v.back()++;
            } else c10v.back()++;

        }

        for(int i = 1; i <= q; i++){
            ll l, r;
            cin >> l >> r;

            ll c00 = c00v[r] - c00v[l - 1];
            ll c10 = c10v[r] - c10v[l - 1];
            ll c01 = c01v[r] - c01v[l - 1];
            ll c11 = c11v[r] - c11v[l - 1];

            ll abceva = abs(c01 - c10);
            if(abceva <= c00 + c11) cout << "YES\n";
            else cout << "NO\n";

        }


    }

    return 0;
}
