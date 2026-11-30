#include <bits/stdc++.h>
#include <climits>
#include <deque>

using namespace std;

#define ll long long

ifstream fin("cactus.in");
ofstream fout("cactus.out");

typedef pair<ll, ll> ip;

ll N, M;
vector<vector<pair<ip, ll>>> adj;

typedef pair<ip, ll> edge;
vector<edge> edges;

ll visited[100'005];
ll depth[100'005] = {0 ,1};
ll stsz[100'005];

void dfsmeta(ll v, ll p){
    stsz[v] = 1;
    visited[v] = 1;
    for(auto c : adj[v]){
        if(p == c.first.first || visited[c.first.first]) continue;
        depth[c.first.first] = depth[v] + 1;
        dfsmeta(c.first.first, v);
        stsz[v] += stsz[c.first.first];
    }
}

vector<ll> edgeorder;
vector<ll> extras;

ll ans = 0;

void ciclu(){
    
    ll currcost = 0;
    ll mincost = LLONG_MAX;

    currcost = 0;
    //costuri inmultite cu cate pozitii viabile au in stanga
    ll prefix = 0;
    //costuri inmultite cu cate pozitii viabile au in dreapta
    ll suffix = 0;

    ll posprefix = 0;
    ll possuffix = 0;

    ll sp = 0;
    ll sufixsp = 0;

    for(int i = 1; i < edgeorder.size(); i++){
        posprefix += 1 + extras[i];
    }
    possuffix += extras[0] + 1;
    // for(auto el : edgeorder){
    //     cout << edges[el].first.first << ' ';
    //     cout << edges[el].first.second << ' ';
    //     cout << edges[el].second << '\n';
    // }
    // cout << '\n';

    for(int i = edgeorder.size() - 1; i >= 1; i--){
        currcost += edges[edgeorder[i]].second * 
            (posprefix) * (possuffix);
        suffix += edges[edgeorder[i]].second * (possuffix); 
        sufixsp += edges[edgeorder[i]].second;
        posprefix -= extras[i] + 1;
        possuffix += extras[i] + 1;
        //cout << edges[edgeorder[i]].second << ' '<< prefix << ' ' << suffix << "typ\n";
        
    }
    // cout << posprefix << ' ' << possuffix << '\n';
    // cout << prefix << ' ' << suffix << '\n';
    cout << currcost << ' ';
    mincost = currcost;

    // costuri care sar peste inceputul arbitrar
    ll hop = 0;

    for(int i = 1; i < (ll) edgeorder.size(); i++){
        posprefix += extras[i-1] + 1;
        prefix += edges[edgeorder[i - 1]].second*(posprefix);
        sp += edges[edgeorder[i - 1]].second;
        
        currcost+=prefix*(extras[i] + 1);
        currcost-=suffix*(extras[i] + 1);
        
        possuffix -= extras[i] + 1;
        suffix -= edges[edgeorder[i]].second * (possuffix); 
        sufixsp -= edges[edgeorder[i]].second;

        hop = 0;
        
        hop += (sp * (posprefix + extras[i] + 1) - prefix) * (possuffix - extras[0] - 1);
        hop += (sufixsp*(possuffix) - suffix) * (posprefix + extras[i] + 1 - extras[0] - 1);

        cout << currcost << ' ';
        cout << hop << "; ";

        mincost = min(mincost, currcost + hop);
    
    } cout << '\n';
    
    
    // for(auto el : edgeorder){
    //     cout << el << ' ';
    // } cout << '\n';

    edgeorder.clear();
    extras.clear();
    ans += mincost;
    

}

deque<int> s;
deque<int> sedg;

set<int> einc;

void dfs(int v, int p){
    s.push_back(v);
    visited[v] = 1;
    for(auto c : adj[v]){
        if(p == c.first.first) continue;
        
        if(visited[c.first.first]){
            if(depth[c.first.first] < depth[v]){
                // cout << '\n';
                // cout << "ciclu " << c.first.first << ' ' << v << '\n';
                // cout << "noduri: ";
                ll last = 0;
                for(int i = s.size() - 1; i >= 0; i--){
                    //cout << s[i] << ' ';
                    if(s[i] == c.first.first) break;
                    extras.push_back(stsz[s[i]] - last - 1);
                    last = stsz[s[i]];
                    edgeorder.push_back(sedg[i - 1]);
                    einc.insert(sedg[i-1]);
                } //cout << '\n';
                edgeorder.push_back(c.second);
                einc.insert(c.second);
                extras.push_back( N - last - 1);
                // cout << "extras: ";
                // for(auto el : extras) cout << el << ' ';
                // cout << '\n';
                ciclu();
            }
            continue;
        }
        
        sedg.push_back(c.second);
        dfs(c.first.first, v);
        sedg.pop_back();
    }
    s.pop_back();
}




int main(){

    fin >> N >> M;

    adj.resize(N + 1);

    for(int i = 0; i < M; i++){
        ll a, b, c;
        fin >> a >> b >> c;

        adj[a].push_back({{b, c}, i});
        adj[b].push_back({{a, c}, i});
        edges.push_back({{a, b}, c});
        
    }

    dfsmeta(1, 0);
    fill(visited, visited + N + 5, 0);

    // for(int i = 1; i <= N; i++){
    //     cout << i << ": ";
    //     cout << depth[i] << "d ";
    //     cout << stsz[i] << "s;\n";
    // }


    dfs(1, 0);

    for(int i = 0; i < M; i++){
        if(einc.count(i)) continue;
        ll a = edges[i].first.first;
        ll b = edges[i].first.second;
        ll c = edges[i].second;

        if(depth[a] > depth[b]) swap(a, b);

        ans += c * stsz[b] * (N - stsz[b]);
    }

    fout << ans << '\n';

    return 0;
}