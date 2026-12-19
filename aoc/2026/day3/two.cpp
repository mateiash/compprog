#include <bits/stdc++.h>

#define ll long long

using namespace std;

ifstream fin("input.in");
vector<string> mat;

bool check(ll r, ll c){
    if(r < 0 || r >= (ll) mat.size()) return false;
    if(c < 0 || c >= (ll) mat.back().size()) return false;
    return mat[r][c] == '#';
}

int main(){

    string s;

    ll ans = 0;

    while(fin >> s){
        mat.push_back(s);
    }

    for(ll i = 0; i < (ll) mat.size(); i++){
        for(ll j = 0; j < (ll) mat.back().size(); j++){
            if(mat[i][j] == '.') continue;

            for(ll k = 0;//(ll) -max(mat.size(), mat.back().size()); 
                k <= (ll)max(mat.size(), mat.back().size());
                k++){
                for(ll l =0;//(ll) -max(mat.size(), mat.back().size()); 
                    l <=(ll) max(mat.size(), mat.back().size());
                    l++){
                    
                    if(k == 0) continue;

                    ans += 
                        check(i-k, j-l) &&  
                        check(i-k-l, j-l+k) &&  
                        check(i-l, j+k); 
                    // if(check(i-k, j-l) &&  
                    //     check(i-k-l, j-l+k) &&  
                    //     check(i-l, j+k)) cout << i << ' ' << j << '\n';
                }
            }
        }
    }

    cout << ans << '\n';

    return 0;
}