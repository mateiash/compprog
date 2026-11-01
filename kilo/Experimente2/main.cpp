#include <algorithm>
#include <bits/stdc++.h>

using namespace std;

#define ll long long

ifstream fin("experimente2.in");
ofstream fout("experimente2.out");

int v[200'005];
int prefix[200'005];

vector<int> cercprefix;
map<int, vector<int>> xoruri;

int main(){

    int C, Q;
    fin >> C >> Q;

    for(int cer = 0; cer < Q; cer++){
        int N;
        fin >> N;

        for(int i = 1; i <= N; i++){
            fin >> v[i];
            prefix[i] = prefix[i - 1] ^ v[i];
        }

        if(C == 1){
            if(prefix[N] == 0){
                fout << "DA\n";
                continue;
            }

            int target = prefix[N];
            int first = -1, second = -1;

            for(int i = 1; i <= N; i++){
                if(prefix[i] == target){
                    first = i;
                    break;
                }
            }
            for(int i = N; i >= 1; i--){
                if((prefix[i-1]^prefix[N]) == target){
                    second = i;
                    break;
                }
            }
            //cout << first << ' ' << second << '\n';

            if((first != -1 && second != -1) && first < second){
                fout << "DA\n";
            } else {
                fout << "NU\n";
            }
            continue;
        }

        if(prefix[N] == 0){
            fout << "DA\n";
            continue;
        }

        int target = prefix[N];
        //cout << target << " target\n";
        
        cercprefix.clear();
        xoruri.clear();

        for(int i = 0; i < 2*N; i++){
            cercprefix.push_back(v[i % N + 1]);
        }

        for(int i = 1; i < (ll) cercprefix.size(); i++){
            cercprefix[i] ^= cercprefix[i - 1];
        }

        for(int i = 0; i < (ll) cercprefix.size(); i++){
            xoruri[cercprefix[i]].push_back(i);
        }

        // for(auto [val , v]:xoruri){
        //     cout << val << ": ";
        //     for(auto el : v){
        //         cout << el << ' ';
        //     } cout << '\n';
        // }

        int last = 0;
        bool good = 0;
        for(int i = 0; i < N; i++){
            //cout << i << " i\n";
            // in fata
            int searchingfor = target ^ last;
            //cout << searchingfor << "; ";
            int first;
            auto it = lower_bound(
                xoruri[searchingfor].begin(),
                xoruri[searchingfor].end(),
                i
            );
            if(xoruri[searchingfor].size() == 0) continue;
            first = (it == xoruri[searchingfor].end()) ? -1 : *it;
            if(first == -1) continue;
            //cout << first << ' ';

            // in spate
            searchingfor = target ^ cercprefix[(i+N - 1)%N + N];
            //cout << searchingfor << "; ";
            int second;
            it = lower_bound(
                xoruri[searchingfor].begin(),
                xoruri[searchingfor].end(),
                (i+N - 1)%N + N
            );
            if(xoruri[searchingfor].size() == 0) continue;
            it--;
            second = (it == xoruri[searchingfor].end()) ? -1 : *it + 1;
            if(second == -1) continue;

            //cout << second << '\n';

            int lenfata = first - i + 1;
            int lenspate = (i+N - 1)%N + N - second + 1;
            //cout << lenfata << ' ' << lenspate << " lens\n";

            if(lenfata + lenspate < N) {
                good = 1;
                break;
            }
            
            last = cercprefix[i];
        }

        if(good){
            fout << "DA\n";
        } else {
            fout << "NU\n";
        }

        // for(int el : cercprefix){
        //     cout << el << ' ';
        // } cout << '\n';

    }

    return 0;
}