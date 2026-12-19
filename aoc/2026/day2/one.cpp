#include <bits/stdc++.h>

#define ll long long

using namespace std;

ifstream fin("input.in");

int main(){

    string s = "roygbv";
    map<char, ll> modulo;
    ll sz = s.size();

    for(ll i = 0; i < s.size(); i++){
        modulo[s[i]] = i;
    }

    ll dist = 0;
    ll pos = 0;

    string code;
    fin >> code;

    for(auto c : code){
        ll totravel = (sz + modulo[c] - pos) % sz;
        if(totravel == 0) totravel = sz;
        dist += totravel;
        pos = modulo[c];
        //cout << totravel << '\n';
    }

    cout << dist << '\n';

    return 0;
}