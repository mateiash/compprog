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
        int n; cin >> n;

        string s; cin >> s;
        // string ss; ss = s;
        // sort(ss.begin(), ss.end());

        // if(ss == s) {
        //     cout << "Bob\n";
        //     return 0;
        // }

        bool typeshi = 0;
        int nr1 = 0;
        for(auto c : s){
            if('1' == c) nr1++;
            else {
                if(nr1 % 2) typeshi = 1; 
            }
        }

        reverse(s.begin(), s.end());
        int nr0 = 0;
        for(auto c : s){
            if('0' == c) nr0++;
            else {
                if(nr0 % 2) typeshi = 1; 
            }
        }

        if(typeshi) cout << "Alice\n";
        else cout << "Bob\n";
    }

    return 0;
}
