#include <bits/stdc++.h>

#define ll long long

using namespace std;

ifstream fin("input.in");

int main(){

    string s = "roygbv";
    map<char, ll> modulo;
    ll sz = s.size();

    map<char, ll> frq;

    for(ll i = 0; i < s.size(); i++){
        modulo[s[i]] = i;
    }


    ll dist = 0;
    ll pos = 0;

    string code;
    fin >> code;

    for(auto c : code){
        frq[c]++;
    }

    for(auto c : code){
        char cmax = 0;
        ll travel = 0;
        for(auto ch : s){
            if(frq[ch] == 0) continue;
            ll totravel = (sz + modulo[ch] - pos) % sz;
            if(totravel == 0) totravel = sz;
            if(totravel > travel){
                travel = totravel;
                cmax = ch;
            }
        }

        dist += travel;
        pos = modulo[cmax];
        frq[cmax]--;
        cout << travel << ' ' << cmax << '\n';
        //cout << totravel << '\n';
    }

    cout << dist << '\n';

    return 0;
}