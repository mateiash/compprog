#include <bits/stdc++.h>

using namespace std;

ifstream fin("input.in");

int main(){

    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    map<int, int> frq;

    int el;
    while(fin >> el){
        frq[el]++;
    }

    vector<pair<int, int>> v;
    for(auto [n, m] : frq){
        v.push_back({m, n});
    }
    sort(v.begin(), v.end());
    //reverse(v.begin(), v.end());

    cout << 
        v[0].second *
        v[1].second *
        v[2].second << '\n';

    return 0;
}