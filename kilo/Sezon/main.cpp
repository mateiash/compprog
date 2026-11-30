#include <bits/stdc++.h>
 
using namespace std;
 
#define ll long long
 
vector<vector<ll>> adj;
 
ll depth[200'005];
ll enter[200'005];
ll leave[200'005];
 
ll timer = 0;
 
vector<vector<ll>> step;
deque<ll> st;
 
void dfs(ll v, ll p){
    timer++;
    enter[v] = timer;
    
    for(ll i = 0; (1 << i) <= (ll) st.size(); i++){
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
 
bool isancestor(ll a, ll b){
    return (
        enter[a] <= enter[b] && leave[b] <= leave[a]
    );
}
 
ll lca(ll a, ll b, ll s, bool first){
    if(isancestor(a, b)) return a;
    if(isancestor(b, a)) return b;
 
    //cout << a << ' ' << b << ' ' << s << endl;
 
    ll ans = a;
    for(ll pas = s; pas >= 0; pas--){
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

ll dist(ll a, ll b){
    ll ancestor = lca(a, b, step[a].size(), true);
    ll dist = depth[a] + depth[b] - 2*depth[ancestor];
    return dist;
}
 
typedef pair<ll, ll> ip;

int main(){
 
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
 
    ll t;
    cin >> t;

    for(ll cer = 0; cer < t; cer++){
        ll N;
        cin >> N;

        ll nrnoduri = N;

        vector<ll> M(N + 1, 0);
        vector<ll> incidenta(N + 1, 0);
    
        set<ip> valori;

        for(ll i = 1; i <= N; i++){
            cin >> M[i];
            valori.insert({M[i], i});
        }

        timer = 0;
        adj.clear(); step.clear();
        adj.resize(N + 1);
        step.resize(N + 1);
    
        for(ll i = 2; i <= N; i++){
            ll a, b;
            cin >> a >> b;

            incidenta[a]++; incidenta[b]++;
            adj[a].push_back(b);
            adj[b].push_back(a);
        }
    
        dfs(1, -1);
    
        ll lastnode = valori.begin()->second;
        ll lasttime = valori.begin()->first;
        incidenta[lastnode]--;
        for(auto c : adj[lastnode]){
            incidenta[c]--;
        }
        if(incidenta[lastnode] != 0){
            cout << '0';
            goto fini;
        }
        valori.erase(valori.begin());
        //cout << "passed\n";
        nrnoduri--;
        while(!valori.empty()){
            ll node = valori.begin()->second;
            ll time = valori.begin()->first;
            incidenta[node]--;
            for(auto c : adj[node]){
                incidenta[c]--;
            }
            nrnoduri--;
            if(incidenta[node] > 0){
                cout << '0';
                //cout << "fail1\n";
                goto fini;
            }
            if(dist(lastnode, node) > time - lasttime || 
                ((time - lasttime) - dist(lastnode, node)) % 2 == 1){
                cout << '0';
                //cout << "fail2\n";
                goto fini;
            }

            if(nrnoduri == 0 && (time - lasttime) - dist(lastnode, node) != 0){
                cout << '0';
                goto fini;
            }
            
            valori.erase(valori.begin());
            lastnode = node;
            lasttime = time;
            //cout << "passed\n";

        }

        cout << '1';

        fini:
        continue;
    
    }

    cout << '\n';

    return 0;
 
}