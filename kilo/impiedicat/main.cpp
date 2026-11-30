#pragma GCC optimize "Ofast"

#include <algorithm>
#include <bits/stdc++.h>
#include <deque>

using namespace std;

#define ll long long

ifstream fin("impiedicat.in");
ofstream fout("impiedicat.out");

int N, Q;

vector<vector<int>> adj;
int d[200'005];
int p[200'005];

deque<int> s;
int intrat[200'005];
int iesit[200'005];
int timer = 0;

int depth[200'005] = {0, 1};
int invdepth[200'005];

int stsz[200'005];

int lcaancestors[19][200'005];

void metadfs(int v, int p){
    s.push_front(v);
    for(int exp = 0; (1 << exp) <(ll) s.size(); exp++){
        lcaancestors[exp][v]=(s[1 << exp]);
    }
    timer++;
    intrat[v] = timer;
    invdepth[v] = N - depth[v];
    stsz[v] = 1;
    for(int c : adj[v]){
        if(c == p) continue;
        depth[c] = depth[v] + 1;
        metadfs(c, v);
        stsz[v] += stsz[c];
    }
    iesit[v] = timer;
    s.pop_front();
}

bool isanc(int a, int b){
    return (intrat[a] <= intrat[b] && iesit[b] <= iesit[a]);
}

int lca(int a, int b){
    if(isanc(a, b)) return a;
    if(isanc(b, a)) return b;

    for(int step = 18; step >= 0; step--){
        if(lcaancestors[step][a] == 0) continue;
        int newnode = lcaancestors[step][a];
        if(isanc(newnode, b)) continue;
        a = newnode;
    }

    return lcaancestors[0][a];
}

int underlca(int a, int b){
    //if(isanc(a, b)) return a;
    if(isanc(b, a)) return b;
    swap(a, b);
    for(int step = 18; step >= 0; step--){
        if(lcaancestors[step][a] == 0) continue;
        int newnode = lcaancestors[step][a];
        if(isanc(newnode, b)) continue;
        a = newnode;
    }

    return a;
}

typedef pair<int, int> ip;
vector<ip> queries;
int qlca[200'005];
int startval[200'005];

vector<int> ans;

deque<int> ms;
deque<int> msdepths;

vector<vector<int>> nodequeries;

int goingup[200'005];

void dfs(int v, int p){
    vector<int>msremoved;
    goingup[v] = 1;
    while(!ms.empty() && d[ms.front()] < d[v]){
        msremoved.push_back(ms.front());
        ms.pop_front();
        msdepths.pop_front();
    }

    if(!ms.empty()) goingup[v] += goingup[ms.front()];
    ms.push_front(v);
    msdepths.push_front(invdepth[v]);

    for(auto q : nodequeries[v]){
        ans[q] += goingup[v];
        int b = lca(queries[q].first, queries[q].second);
        auto it = upper_bound(msdepths.begin(), msdepths.end(), invdepth[b]);
        startval[q] = d[ms[prev(it) - msdepths.begin()]];
        if(it == msdepths.end()) continue;
        int ind = it - msdepths.begin();
        ans[q] -= goingup[ms[ind]]; 
    }    
    
    for(auto c : adj[v]){
        if(c == p) continue;
        dfs(c, v);
    }
    
    ms.pop_front();
    msdepths.pop_front();
    while(!msremoved.empty()){
        ms.push_front(msremoved.back());
        msdepths.push_front(invdepth[msremoved.back()]);
        msremoved.pop_back();
    }

}

struct path{
    int id;
    int startnode;
    int endnode;
    int up;
    vector<int> values;
};

int apartenenta[200'005];
vector<path> paths;
vector<vector<ip>> tags;

void splitdfs(int v, int p){
    int maxsz = 0;
    int maxchild = 0;
    for(auto c : adj[v]){
        if(c == p) continue;
        splitdfs(c, v);
        if(stsz[c] > maxsz){
            maxsz = stsz[c];
            maxchild = c;
        }
    }

    if(maxsz == 0){
        path newpath;
        newpath.id = paths.size();
        newpath.startnode = v;
        newpath.endnode = v;
        newpath.values.push_back(d[v]);
        newpath.up = -1;
        paths.push_back(newpath);
        apartenenta[v] = newpath.id;
        return;
    }

    apartenenta[v] = apartenenta[maxchild];
    int id = apartenenta[v];
    paths[id].startnode=v;
    paths[id].values.push_back(d[v]);

    for(auto c : adj[v]){
        if(c == p) continue;
        if(c == maxchild) continue;

        paths[apartenenta[c]].up = id;

    } 

}

void buildchain(int chain){
    //cout << "chain: " << chain << '\n';

    vector<vector<ip>> pointqueries(paths[chain].values.size());
    
    int dstart = depth[paths[chain].startnode];
    int dend = depth[paths[chain].endnode];
    
    for(auto q : tags[chain]){
        //cout << q << " fit ";
        int fitstart = max(0, 
            depth[qlca[q.first]] - depth[paths[chain].startnode]);

        int fitend = min((ll)paths[chain].values.size(), 
            (ll)depth[q.second] - depth[paths[chain].startnode]);
        
        //cout << fitstart << ' ' << fitend << '\n';

        pointqueries[fitstart].push_back({fitend, q.first});
    }

    ms.clear();
    deque<int> msval;
    vector<int> dp(paths[chain].values.size());

    for(int i = paths[chain].values.size() - 1; i >= 0; i--){
        while(!ms.empty() && 
            paths[chain].values[ms.front()] < paths[chain].values[i]){

            ms.pop_front();
            msval.pop_front();
        }
        
        dp[i] = 1;
        if(!ms.empty()) dp[i] += dp[ms.front()];
    
        ms.push_front(i);
        msval.push_front(paths[chain].values[i]);
        

        for(auto [fitend, q] : pointqueries[i]){
            auto sit = lower_bound(msval.begin(), msval.end(), startval[q]);
            if(sit == msval.end()) continue;
            
            int ind = ms[sit - msval.begin()];
            if(ind > fitend) continue;

            ans[q] += dp[ind];

            //cout << dp[ind] << " dpind\n";

            auto it = upper_bound(ms.begin(), ms.end(), fitend);
            if(it != ms.end()){
                ans[q] -= dp[*it];
                //cout << dp[*it] << " dp*it\n";

            }

            startval[q] = max(startval[q], paths[chain].values[*prev(it)]);

        }
    
    }
    
}

bool chainsvisited[200'005];
void builddfs(int v, int p){
    if(chainsvisited[apartenenta[v]] == 0){
        buildchain(apartenenta[v]);
        chainsvisited[apartenenta[v]] = 1;
    }
    for(auto c : adj[v]){
        if(c == p) continue;
        builddfs(c, v);
    }
    
}

int main(){

    fin >> N >> Q;

    adj.resize(N + 1);
    
    nodequeries.resize(N + 1);

    for(int i = 1; i <= N; i++){
        fin >> d[i];
    }

    for(int i = 2; i <= N; i++){
        int pa; fin >> pa;
        adj[pa].push_back(i);
        adj[i].push_back(pa);
        p[i] = pa;
    }

    for(int i = 0; i < Q; i++){
        int a, b;
        fin >> a >> b;
        queries.push_back({a, b});
        ans.push_back(0);
        nodequeries[a].push_back(i);
    }

    metadfs(1, 0);
    dfs(1, 0);
    
    splitdfs(1, 0);

    /*
    for(int i = 1; i <= N; i++){
        cout << i << ": " << apartenenta[i] << '\n';
    }

    cout << '\n';

    for(auto el : paths){
        cout << el.id << ": ";
        cout << el.startnode << ' ' << el.endnode << '\n';
        cout << el.up << '\n';
        for(auto e : el.values) cout << e << ' ';
        cout << '\n';
    }
    */
    tags.resize(paths.size());

    for(int i = 0; i < Q; i++){
        int a = queries[i].first;
        int b = queries[i].second;
        if(isanc(b, a)) continue;

        int anc = underlca(a, b);
        qlca[i] = anc;


        int chain = apartenenta[b];
        int whateverbro = b;

        while(chain != -1 && 
            (
            (isanc(anc, paths[chain].startnode) && isanc(paths[chain].startnode, b)) ||
            (isanc(paths[chain].startnode, anc) && isanc(anc, paths[chain].endnode))
            )
        ){
            tags[chain].push_back({i, whateverbro});
            whateverbro = p[paths[chain].startnode];
            chain = paths[chain].up;
        }
    }

    for(int i = 0; i < (ll) paths.size(); i++){
        reverse(paths[i].values.begin(), paths[i].values.end());
    }

    builddfs(1, 0);

    for(int i = 0; i < Q; i++){
        fout << ans[i] << '\n';
    }


    return 0;
}