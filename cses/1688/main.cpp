#include <bits/stdc++.h>

using namespace std;

#define ll long long

vector<vector<int>> adj;

int depth[200'005];
int enter[200'005];
int leave[200'005];

int timer = 0;

vector<vector<int>> step;
deque<int> st;

void dfs(int v, int p){
    timer++;
    enter[v] = timer;
    
    for(int i = 0; (1 << i) <= (ll) st.size(); i++){
        step[v].push_back(st[(1 << i)-1]);
    }

    st.push_front(v);
    depth[v] = st.size();
    for(auto c : adj[v]){
        if(c == p) continue;
        dfs(c, v);
    }
    st.pop_front();

    leave[v] = timer;
}

bool isancestor(int a, int b){
    return (
        enter[a] <= enter[b] && leave[b] <= leave[a]
    );
}

int lca(int a, int b, int s, bool first){
    if(isancestor(a, b)) return a;
    if(isancestor(b, a)) return b;

    //cout << a << ' ' << b << ' ' << s << endl;

    int ans = a;
    for(int pas = s; pas >= 0; pas--){
        if(pas >= (ll) step[a].size()) continue;
        if(isancestor(step[a][pas], b)) continue;
        ans = lca(step[a][pas], b, pas-1, false);
        break;
    }
    if(!first)
        return ans;
    else
        return step[ans][0];
}

int main(){

    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, Q;
    cin >> N >> Q;

    adj.resize(N + 1);
    step.resize(N + 1);

    for(int i = 2; i <= N; i++){
        int a;
        cin >> a;

        adj[a].push_back(i);
        adj[i].push_back(a);
    }

    dfs(1, -1);

    for(int i = 1; i <= Q; i++){
        int a, b;
        cin >> a >> b;
        cout << lca(a, b, step[a].size(), true) << '\n';
        // cout.flush();
        // cout << isancestor(a, b) << ' ';
        // cout << isancestor(b, a) << '\n';
    }

    // for(int i = 1; i <= N; i++){
    //     cout << i << ": ";
    //     for(auto el : step[i]) cout << el << ' ';
    //     cout << '\n';
    // }

    return 0;

}