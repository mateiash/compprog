#include <bits/stdc++.h>

using namespace std;

#define ll long long

ifstream fin("galeti.in");
ofstream fout("galeti.out");

int main(){

    ll n, e;
    fin >> n >> e;

    ll m = 0;
    while(true){
        ll val = e - m*(m + 1)/2;
        
        if(n - m - 1 <= val && val <= (m + 1)*(n - m - 1)) break;
        m++;
    }
// noduri ramase : n - m - 1
    vector<int> leavesig(m + 1, 0);
    ll val = e - m*(m + 1)/2 - (n - m - 1);
    //cout << m << '\n';
    int appended = 0;
    while(val){
        appended ++;
        ll substracted = min(val, m); 
        if(substracted != 0) leavesig[substracted]++;
        val -= substracted;
    }

    leavesig[0] += n - m - 1 - appended;

    // for(int i = 0; i <(ll) leavesig.size(); i++){
    //     cout << leavesig[i] << ' ';
    // } cout << '\n';

    vector<int> nonleaves{1};
    int point = 1;
    for(auto el : leavesig){
        point++;
        while(el){
            fout << point << ' ' << nonleaves.back() << '\n';
            point++;
            el--;
        }
        nonleaves.push_back(point);
    }
    nonleaves.pop_back();
    while(nonleaves.size() >= 2) {
        fout << nonleaves.back() << ' ';
        fout << *prev(prev(nonleaves.end())) << '\n';
        nonleaves.pop_back();
    }

    return 0;
}