#include <bits/stdc++.h>

using namespace std;

#define ll long long

#define LEN 2'000'000'050LL

ifstream fin("festival.in");
ofstream fout("festival.out");

struct festi{
    ll T;
    ll X;
    ll S;
};

bool operator<(const festi& a, const festi& b){
    return a.T < b.T;
}


int main(){

    int N, D;
    fin >> N >> D;

    vector<festi> festivale;
    for(int i = 1; i <= N; i++){
        int T, X, S;
        fin >> T >> X >> S;

        festivale.push_back({T, X, S});
    }

    ll ans = 0;
    sort(festivale.begin(), festivale.end());

    // for(auto el : festivale){
    //     ll loc = max(
    //         query2(segtree, max(el.X - D, -LEN), el.X-1, el.X-el.T, LEN),
    //         query2(segtree2, el.X + 1, min(D + el.X, LEN), -LEN, el.T + el.X)
    //     ) + el.S;

    //     ans = max(ans, loc);

    //     update2(segtree, el.X, el.X - el.T, loc);
    //     update2(segtree2, el.X, el.X + el.T, loc);
    // }

    // fout << ans << '\n';

    // rand  

    return 0;
}