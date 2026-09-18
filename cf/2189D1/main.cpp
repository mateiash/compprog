#include <bits/stdc++.h>

#define ll long long
#define ull unsigned long long

using namespace std;

#define MOD 1'000'000'007

int main(){
    int t;
    cin >> t;

    for(int cer = 0; cer < t; cer++){
        ll n, c;
        cin >> n >> c;
        
        string s;
        cin >> s;
    
        if(s.back() == '0'){
            cout << "-1\n";
            continue;
        }

        s.pop_back();
        reverse(s.begin(), s.end());
        ll ans = 1;
        for(auto cc : s){
            ll mul = 1;
            if(cc == '1') {
                ans = ans * 2 % MOD;
                mul = 2;
            } else {
                ans = ans * (n - 2) % MOD;
                mul = n - 2;
            }
            mul = gcd(mul, c);
            c /= mul;
            n--;
        }

        if(ans == 0 || c == 1){
            cout << "-1\n";
            continue;
        }

        cout << ans << '\n';
        
    }

    return 0;
}
