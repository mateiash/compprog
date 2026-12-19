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
    ll lastright = 0;

    for(auto c : adj[v]){
        if(c == p) continue;
        dfs(c, v);
        stval[v] += stval[c];
    }
    vector<ll> prefixe = {0};
    for(auto c : adj[v]){
        if(c == p) continue;
        prefixe.push_back(prefixe.back() + stval[c] + extr[c]);
        lastright = extr[c];
    }

    prefixe.back()-=lastright;
    ans = max(ans, stval[v]);
    ll minprefix = 0;
    for(ll i = 1; i < (ll) prefixe.size(); i++){
        ans = max(ans, prefixe[i] - minprefix);
        minprefix = min(minprefix, prefixe[i]);
    }
}

ll dpmax[1'000'005];
ll dpmin[1'000'005];

ll depth = 0;

void dfsdp(ll v, ll p){
    depth++;
    ll children;
    for(auto c : adj[v]){
        if(c == p) continue;
        dfsdp(c, v);
    }
    // impar muta max
    // par muta min

    if(children == 0){
        depth--;
        return;
    }
    if(depth % 1){}

    depth--;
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

    adj.resize(nodid + 1);
    for(ll i = 1; i <= nodid; i++){
        adj[i].push_back(parinti[i]);
        adj[parinti[i]].push_back(i);
    }

    if(C == 1){
        dfs(1, 0);
        ans = max(ans, stval[1]);

        fout << ans << '\n';
        return 0;
    }

    
    return 0;
}