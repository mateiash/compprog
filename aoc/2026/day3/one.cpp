#include <bits/stdc++.h>

#define ll long long

using namespace std;

ifstream fin("input.in");

int main(){

    vector<string> mat;
    string s;

    ll ans = 0;

    while(fin >> s){
        mat.push_back(s);
    }

    for(ll i = 0; i < (ll) mat.size(); i++){
        for(ll j = 0; j < (ll) mat.back().size(); j++){
            if(mat[i][j] == '.') continue;

            for(ll l = 1; l <= min(i, j); l++){
                ans += 
                    (mat[i][j-l] == '#') &&  
                    (mat[i-l][j] == '#') &&  
                    (mat[i-l][j-l] == '#'); 
            }

        }
    }

    cout << ans << '\n';

    return 0;
}