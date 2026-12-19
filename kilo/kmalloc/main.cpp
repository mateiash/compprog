#include <bits/stdc++.h>
#include "kmalloc.h"

using namespace std;

#define ll long long

ifstream fin("kmalloc.in");
ofstream fout("kmalloc.out");

typedef pair<ll, ll> ip;

int main(){

    ll N, P;
    fin >> N >> P;

    vector<ip> intervale;
    set<ip> ocupate;

    for(int i = 1; i <= P; i++){
        ll l, r;
        fin >> l >> r;
        intervale.push_back({l, r});
        ocupate.insert({l, r});
    }

    init(N, P, intervale);
    fout << "ocupate:\n";
    for(auto [l, r] : ocupate){
        fout << l << ' ' << r << '\n';
    }

    fout << '\n';
    
    ll size; 
    while(fin >> size){
        fout << "asking for " << (1 << size) << '\n';
        ll l = kmalloc(size);
        if(l >= N){
            fout << "failed!\n";
            return 0;
        }
        fout << "ocuppying " << l << ' ' << l + (1 << size) - 1 << '\n';
        ocupate.insert({l, l + (1 << size) - 1});
        // cout << "ocupate:\n";
        // for(auto [l, r] : ocupate){
        //     cout << l << ' ' << r << '\n';
        // }
        // cout << '\n';
    }

    fout << "\n";
    fout << "ocupate:\n";
    for(auto [l, r] : ocupate){
        fout << l << ' ' << r << '\n';
    }
    fout << '\n';

    return 0;
}