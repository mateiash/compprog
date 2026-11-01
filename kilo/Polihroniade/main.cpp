#include <bits/stdc++.h>

using namespace std;

#define ll long long

ifstream fin("test.in");
ofstream fout("test.out");

#define in cin
#define out cout

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    int P, T;
    in >> P >> T;

    for(int cer = 0; cer < T; cer++){
        int N;
        in >> N;

        int totalpopcnt = 0;
        vector<bitset<1'005>> mat;
        for(int i = 1; i <= N; i++){
            string s; in >> s;

            bitset<1'005> bs{s};
            totalpopcnt += bs.count();
            mat.push_back(bs);
        }

        vector<bool> vizitate(mat.size());

        bool started = false;
        int pc1 = 0; int cnt1 = 0;
        bitset<1'005> bm1; 
        for(int i = 0; i < mat.size(); i++){
            if(vizitate[i] == 1) continue;
            if(!started){
                bm1 = mat[i];
                started = true;
                vizitate[i] = true;
                pc1 = bm1.count();
                cnt1 = 1;
                continue;
            }
            if(mat[i] == bm1){
                vizitate[i] = true;
                cnt1++;
            }
        }

        started = false;
        int pc2 = 0; int cnt2 = 0;
        bitset<1'005> bm2; 
        for(int i = 0; i < mat.size(); i++){
            if(vizitate[i] == 1) continue;
            if(!started){
                bm2 = mat[i];
                started = true;
                vizitate[i] = true;
                pc2 = bm2.count();
                cnt2 = 1;
                continue;
            }
            if(mat[i] == bm2){
                vizitate[i] = true;
                cnt2++;
            }
        }

        // cout << bm1 << ' ' << cnt1 << '\n';
        // cout << bm2 << ' ' << cnt2 << '\n';

        if(cnt1 + cnt2 != N){
            out << "0\n";
            continue;
        }

        if(
            totalpopcnt != N*N - (N*N/2) ||
            totalpopcnt != (N*N/2)
        ) {
            out << "0\n";
            continue;
        }

        if(
            cnt2*pc2 + cnt1*pc1 != totalpopcnt
        ) {
            out << "0\n";
            continue;
        }

        if(
            abs(cnt1 - cnt2) > 1
        ) {
            out << "0\n";
            continue;
        }

        if(
            abs(pc1 - pc2) > 1
        ) {
            out << "0\n";
            continue;
        }

        if((bm1 & bm2) != bitset<1'005>{0}){
            out << "0\n";
            continue;
        }

        out << "1\n";
        // for(auto el : mat ){
        //     out << el << '\n';
        // }

    }

    return 0;
}