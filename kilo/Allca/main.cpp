#pragma GCC optimize "Ofast"
#include <bits/stdc++.h>

using namespace std;

#define ll long long

ifstream fin("allca.in");
ofstream fout("allca.out");

ll N, M;

ll A[400'005];
vector<vector<ll>> adj;

ll tin[200'005];
ll tout[200'005];
ll timer = 0;

ll up[19][200'005];
deque<ll> st;

void dfs(ll v, ll p){
    timer++;
    tin[v] = timer;
    st.push_front(v);

    for(ll step = 0; (1LL << step) < (ll) st.size(); step++){
        up[step][v] = st[(1LL << step)];
    }

    for(auto c : adj[v]){
        if(c == p) continue;
        dfs(c, v);
    }

    st.pop_front();
    tout[v] = timer;
}

bool isanc(ll a, ll b){
    return (
        tin[a] <= tin[b] &&
        tout[b] <= tout[a]
    );
}

ll lca(ll a, ll b){
    if(isanc(a, b)) return a;
    if(isanc(b, a)) return b;

    for(int step = 18; step >= 0; step--){
        if(up[step][a] == 0) continue;
        ll nod = up[step][a];
        if(isanc(nod, b)) continue;

        a = nod;

    }

    return up[0][a];
}

int main(){
    fin >> N;

    adj.resize(N + 1);

    for(int i = 1; i <= N - 1; i++){
        ll a, b;
        fin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    fin >> M;
    for(int i = 1; i <= M; i++){
        fin >> A[i];
    }

    dfs(1, 0);
    ll ans = 0;

    ans += A[1];
    typedef pair<ll, ll> ip;

    deque<ip> ms = {{A[1], 1}};
    ll sum = A[1];
    for(ll r = 2; r <= M; r++){
        ll nod = lca(A[r-1], A[r]);
        ll cnt = 0;
        while(ms.empty() == false 
        && isanc(nod, ms.back().first)){
            sum -= ms.back().first * ms.back().second;
            cnt += ms.back().second; 
            ms.pop_back();
        }
        sum += A[r];
        sum += nod * cnt; 
        ms.push_back({nod, cnt});
        ms.push_back({A[r], 1});
        ans += sum;
    }

    fout << ans << '\n';

    return 0;
}