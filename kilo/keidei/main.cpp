#include <bits/stdc++.h>

using namespace std;

#define ll long long

ifstream fin("keidei.in");
ofstream fout("keidei.out");

vector<int> stsize;
vector<vector<int>> adj;

vector<int> dfsorder;

vector<vector<int>> startstop;

vector<int> depth(10'005);
vector<vector<int>> depths;

vector<int> parinte(10'005);

void dfs(int n, int p){
    depth[n] = depth[p] + 1;
    parinte[n] = p;
    depths[depth[n]].push_back(n);
    dfsorder.push_back(n);
    // stop
    startstop[n].push_back(dfsorder.size()-2);
    int st = 1;
    for(auto c : adj[n]){
        if(c == p) continue;
        // start
        startstop[c].push_back(dfsorder.size());
    }
    for(auto c : adj[n]){
        if(c == p) continue;
        dfs(c, n);
        st += stsize[c];
    }
    for(auto c : adj[n]){
        if(c == p) continue;
        // stop
        startstop[c].push_back(dfsorder.size() - 1);
    }
    stsize[n] = st;
    // start
    startstop[n].push_back(dfsorder.size());
}

vector<int> segtree[4*10'000 + 5];

void update(int v, int l, int r, int ql, int qr, int val){
    if(qr < l || ql > r) return;
    if(ql <= l && r <= qr){
        segtree[v].push_back(val);
        return;
    }
    int mid = (l + r)/2;
    update(2*v, l, mid, ql, qr, val);
    update(2*v + 1, mid + 1, r, ql, qr, val);
}

bitset<10'005> bs[4*10'000+5];
bitset<10'005> rasp[10'005];

void stdfs(int v, int l, int r){
    // cout << '[';
    // cout << l << "; " << r << "]\n";
    bs[v] = bs[v/2];
    for(auto x : segtree[v]){
        bs[v] |= bs[v] << x;
        // cout << x << '\n';
    }
    if(l == r){
        rasp[l] = bs[v];
        return;
    }
    int mid = (l + r)/2;
    stdfs(2*v, l, mid);
    stdfs(2*v + 1, mid + 1, r);

}

int adancimetinta = -1;
int metricatuff[10'005];
void dfsmetrica(int n, int p){
    int r = 0;
    if(depth[n] == adancimetinta){
        metricatuff[n] = 1;
        return;
    }
    for(auto c : adj[n]){
        if(c == p) continue;
        dfsmetrica(c, n);
        r+=metricatuff[c];
    }
    metricatuff[n] = r;
}

int main(){

    int C, N, K;
    fin >> C >> N >> K;

    depths.resize(N + 1);
    adj.resize(N + 1);
    stsize.resize(N + 1);
    startstop.resize(N + 1);
    
    for(int i = 1; i <= N - 1; i++){
        int a, b;
        fin >> a >> b;

        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    dfsorder.push_back(-1);
    dfs(1, 0);

    if(C == 1){

        for(int i = 2; i <= N; i++){
            for(int j = 0; j < (ll) startstop[i].size(); j+=2){
                if(startstop[i][j]>startstop[i][j+1]) continue;
                update(1, 1, N, startstop[i][j], startstop[i][j + 1], stsize[i]);
            }
        }

        bs[0] = 1;
        stdfs(1, 1, N);

        vector<int> ans;

        for(int i = 1; i <= N; i++){
            if(K - depth[dfsorder[i]] >= 0 &&
                rasp[i][K - depth[dfsorder[i]]]){
                ans.push_back(dfsorder[i]);
            }
        }

        sort(ans.begin(), ans.end());
        for(auto el : ans){
            fout << el << ' ';
        }fout << '\n';
        return 0;

    }
    int sum = 0;
    for(auto v : depths){
        sum += v.size();
        adancimetinta++;
        if(sum >= K){
            sum -= v.size();
            break;
        }
    }

    dfsmetrica(1, 0);

    for(int i = 2; i <= N; i++){
        for(int j = 0; j < (ll) startstop[i].size(); j+=2){
            if(startstop[i][j]>startstop[i][j+1]) continue;
            update(1, 1, N, startstop[i][j], startstop[i][j + 1], metricatuff[i]);
        }
    }

    bs[0] = 1;
    stdfs(1, 1, N);

    vector<int> ans;

    for(int i = 1; i <= N; i++){
        if(depth[dfsorder[i]] != adancimetinta) continue;
        if(K - sum - 1 >= 0 &&
            rasp[i][K - sum - 1]){
            ans.push_back(dfsorder[i]);
        }
    }

    sort(ans.begin(), ans.end());
    for(auto el : ans){
        fout << el << ' ';
    }fout << '\n';

    return 0;
}