#include <bits/stdc++.h>
#include <climits>

using namespace std;

#define ll long long

ifstream fin("eddy.in");
ofstream fout("eddy.out");

ll noduri[1'000'005];
ll parinti[1'000'005];
ll stval[1'000'005];

ll extl[1'000'005];
ll extr[1'000'005];

vector<vector<ll>> adj;

ll ans = LLONG_MIN;

void dfs(ll v, ll p){
    stval[v] = noduri[v];
    // ll lastright = 0;

    for(auto c : adj[v]){
        if(c == p) continue;
        dfs(c, v);
        stval[v] += stval[c];
    }
    vector<ll> prefixe = {0};
    vector<ll> prefixe2 = {0};
    ll firstleft = LLONG_MAX;
    ll lastright = 0;
    for(auto c : adj[v]){
        if(c == p) continue;
        if(firstleft == LLONG_MAX){
            firstleft = extl[c];
            prefixe[0] += extl[c];
        }
        prefixe.push_back(prefixe.back() + stval[c] + extr[c]);
        prefixe2.push_back(prefixe2.back() + stval[c] + extl[c]);
        lastright = extr[c];
    }

    ans = max(ans, stval[v]);
    ll minprefix = prefixe[0];
    for(ll i = 1; i < (ll) prefixe.size(); i++){
        ans = max(ans, prefixe2[i] - minprefix);
        minprefix = min(minprefix, prefixe[i]);
    }
}

int main(){

    ll C, N, K;
    fin >> C >> N >> K;
    
    string s;
    fin >> s;

    vector<ll> V;
    for(ll i = 1; i <= N; i++){
        ll el; fin >> el;
        V.push_back(el);
    }

    ll nodid = 0;
    deque<ll> st = {0};
    
    for(ll i = 0; i < (ll) s.size(); i++){
        char c = s[i];
        if(c == '('){
            nodid++;
            parinti[nodid] = st.back();
            st.push_back(nodid);
            if(i > 0){
                extl[nodid] = V[i-1];
            }
        } else {
            if(i < (ll)V.size()){
                extr[st.back()] = V[i];
            }
            st.pop_back();
            
        }
        if(i < (ll) V.size()){
            noduri[st.back()] += V[i];
        }
    }

    // for(ll i = 1; i <= nodid; i++){
    //     cout << i << ": ";
    //     cout << parinti[i] << ' ' << noduri[i] << "; ";
    //     cout << extl[i] << ' ' << extr[i] << ";\n";
    // }



    adj.resize(nodid + 1);
    for(ll i = 1; i <= nodid; i++){
        adj[i].push_back(parinti[i]);
        adj[parinti[i]].push_back(i);
    }

    

    dfs(1, 0);
    ans = max(ans, stval[1]);

    fout << ans << '\n';
    
    return 0;
}