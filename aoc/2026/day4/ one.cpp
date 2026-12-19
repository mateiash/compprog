#include <bits/stdc++.h>

#define ll long long

using namespace std;

ifstream fin("input.in");

int main(){

    string s;

    ll ans = 0;
    while(fin >> s){

        for(int i = 1; i <= (ll)s.size(); i++){
            bool bad = false;

            for(int j = 0; j < i; j++){

                char c = 0;
                for(int k = j; k < (ll)s.size(); k+=i){
                    if(s[k] == '?') continue;
                    if(c != 0 && c != s[k]){
                        bad = true;
                        break;
                    }
                    c = s[k];
                }
                if(bad) break;
            }
            if(!bad){
                cout << i << '\n';
                ans += i;
                break;
            }
        }
    }

    cout << '\n' << ans << '\n';

    return 0;
}