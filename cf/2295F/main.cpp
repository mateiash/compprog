#include <bits/stdc++.h>
#include <climits>

#define ll long long
#define ull unsigned long long

using namespace std;

typedef pair<ll, ll> ip;

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    for(int cer = 0; cer < t; cer++){
        int n, m, s;

        cin >> n >> m >> s;
        vector<ll> h(n + 1);

        for(int i = 1; i <= n; i++){
            cin >> h[i];
        }

        vector<set<ip>> adj(n + 1);

        for(int i = 1; i <= m; i++){
            ll a, b;
            cin >> a >> b;

            adj[a].insert({h[b] - h[a], b});
            adj[b].insert({h[a]-h[b], a});
        }

        vector<ll> ans(n + 1, LLONG_MAX);
        deque<pair<ip, ll>> q = {{{0, s}, 0}};

        while(q.empty() == false){
            auto node = q.front();
            q.pop_front();

            ans[node.first.second] = min(ans[node.first.second], node.second);

            while(adj[node.first.second].empty() == false 
                && adj[node.first.second].begin() -> first <= 2*node.first.first
            ){
                auto el = *adj[node.first.second].begin();
                ll step = node.second + 1;
                if(h[el.second] >= h[node.first.second]){
                    step = node.second;
                } else {
                    step = node.second + 1;
                }
                ll addedvalue = 0;
                addedvalue = max(0LL, h[node.first.second] - h[el.second]);

                adj[node.first.second].erase(el);
                adj[el.second].erase({h[node.first.second] - h[el.second], node.first.second});

                // cout << addedvalue << ' ' << el.second << " added \n";


                q.push_back({{addedvalue, el.second}, step});

            }

        }

        for(int i = 1; i <= n; i++){
            if(ans[i] == LLONG_MAX){
                cout <<"-1 ";
                continue;
            }
            cout << ans[i] << ' ';

        } cout << '\n';



    }

    return 0;
}
