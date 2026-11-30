#include <bits/stdc++.h>
#include <ios>

using namespace std;

#define ll long long

ifstream fin("secvxor.in");
ofstream fout("secvxor.out");

int ciur[1'000'005];

ll a[100'005];
ll prefixe[100'005];
ll sufixe[100'005];

ll mob[1'000'005];

int main(){

    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    ciur[1] = 1;
    for(int i = 2; i <= 1'000'000; i++){
        if(ciur[i] != 0) continue;
        for(int j = i; j <= 1'000'000; j+=i){
            ciur[j] = i;
        }
    }

    int N; fin >> N;

    for(int i = 1; i <= N; i++){
        fin >> a[i];
    }

    for(int i = 1; i <= N; i++){
        int cpel = a[i];
        set<int> factori;
        
        while(cpel > 1){
            factori.insert(ciur[cpel]);
            cpel /= ciur[cpel];
        }

        vector<int> factoriv; for(auto el : factori) factoriv.push_back(el);

        for(int mask = 1; mask < (1 << factoriv.size()); mask++){
            int fact = 1;
            int cnt = 0;
            for(int i = 0; i < (ll) factoriv.size(); i++){
                if((mask >> i) & 1){
                    fact *= factoriv[i];
                    cnt++;
                }
            }
            if(cnt % 2){
                prefixe[i] += mob[fact];
            } else {
                prefixe[i] -= mob[fact];
            }
            mob[fact]++;
        }

        //cout << prefixe[i] << ' ';
        
    } //cout << '\n';

    fill(mob, mob + 1'000'003, 0);
    for(int i = N; i >= 1; i--){
        int cpel = a[i];
        set<int> factori;
        
        while(cpel > 1){
            factori.insert(ciur[cpel]);
            cpel /= ciur[cpel];
        }

        vector<int> factoriv; for(auto el : factori) factoriv.push_back(el);

        for(int mask = 1; mask < (1 << factoriv.size()); mask++){
            int fact = 1;
            int cnt = 0;
            for(int i = 0; i < (ll) factoriv.size(); i++){
                if((mask >> i) & 1){
                    fact *= factoriv[i];
                    cnt++;
                }
            }
            //cout << '\n' << mob2[fact] << ' ' << fact << "mob2\n"; 
            if(cnt % 2){
                sufixe[i] += mob[fact];
            } else {
                sufixe[i] -= mob[fact];
            }
            mob[fact]++;
        }

        //cout << sufixe[i] << ' ';
        
    } //cout << '\n';


    ll xorres = 0;
    ll loc = 0;
    for(int i = 1; i <= N; i++){
        loc += sufixe[i];
        loc -= prefixe[i - 1];

        if(loc % 2){
            xorres ^= a[i];
        }

    }

    fout << xorres << '\n';

    return 0;
}