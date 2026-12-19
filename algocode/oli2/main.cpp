#include <bits/stdc++.h>

using namespace std;

#define ll long long

ifstream fin("smidgematch.in");
ofstream fout("smidgematch.out");

int main(){

    ll C, N;
    fin >> C >> N;

    if(C == 1){
        ll ans = 0;

        for(ll i = 1; i <= N; i++){
            ll A, B;
            fin >> A >> B;

            ll right = -A*B;

            if(A > 0 || B > 0){
                ans++;
                continue;
            }

        }

        fout << N - ans << '\n';
        return 0;
    }

    

    return 0;
}