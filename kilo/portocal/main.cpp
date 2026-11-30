#include <bits/stdc++.h>

using namespace std;

#define ll long long

const int INF = INT_MAX/2;
const ll MOD = 1'000'000'009;


int N, M, K; 

vector<vector<int>> adj;

vector<int> val;
vector<int> S;

ll fastexp(ll a, ll e){
    ll r = 1;
    while(e){
        if(e & 1){
            r = r * a % MOD;
        }

        a = a * a % MOD;

        e >>= 1;
    }
    return r;
}


int depths[500'005];
int depth = 0;

int stsz[500'005];
int stszvar[500'005];


ll dp[500'005];
ll ways[500'005];

void dfs(int v, int p){
    depth++;
    depths[v] = depth;

    stsz[v] = 1;
    if(val[v] == -1) stszvar[v] = 1;
    
    for(auto c : adj[v]){
        if(c == p) continue;
        dfs(c, v);
        stsz[v] += stsz[c];
        stszvar[v] += stszvar[c];
    }

    if(val[v] == -1 && S[depth] == M){
        if(depth < K) dp[v]++;
        for(auto c : adj[v]){
            if(c == p) continue;
            dp[v] += dp[c];
        }
    } else if(val[v] == -1) {
        // 0
    } else if(val[v] == S[depth]) {
        if(depth < K) dp[v]++;
        for(auto c : adj[v]){
            if(c == p) continue;
            dp[v] += dp[c];
        }
    } else if(val[v] < S[depth]){
        dp[v] = stsz[v];
    }

    ll childways = 1;
    for(auto c : adj[v]){
        if(c == p) continue;
        childways = childways * ways[c] % MOD;
    }

    if(val[v] != -1){
        if(val[v] == S[depth])
            ways[v] = childways;
        else
            ways[v] = fastexp(M, stszvar[v]);

        depth--;
        return;
    }

    ll sumdp = 0;
    for(auto c : adj[v]){
        if(c == p) continue;
        sumdp += dp[c];
    }

    if(depth > K){
        ways[v] = fastexp(M, stszvar[v]);
    } else if (depth == K){
        if(S[depth] == M){
            ways[v] += fastexp(M, stszvar[v] - 1);
        } else {
            ways[v] += (M - S[depth]) * fastexp(M, stszvar[v] - 1);
            if(sumdp == 0){
                ways[v] += childways;
            }
        }
    } else {
        if(S[depth] == M){
            if(dp[v] == stsz[v]){
                ways[v] += fastexp(M,  stszvar[v]);
            } else {
                ways[v] += childways;
            }
        } else {
            ways[v] += (M - S[depth]) * fastexp(M, stszvar[v] - 1) % MOD;
        }
    }

    ways[v] %= MOD;

    depth--;
}

ll dpchained[500'005];
ll dpbroken[500'005];

ll wayschained[500'005];
ll waysbroken[500'005];

void dfsbroken(int v, int p){
    
    if(depth > K) return;

    for(auto c : adj[v]){
        if(c == p) continue;
        dfsbroken(c, v);
    }

    depth = depths[v];

    ll chainedtransition = 0;
    ll mindif = INF;
    ll chainedused = 0;

    for(auto c : adj[v]){
        if (c == p) continue;
        if(dpchained[c] <= dpbroken[c]){
            chainedused++;
            chainedtransition += dpchained[c];
        } else {
            chainedtransition += dpbroken[c];
            mindif = min(mindif, dpchained[c] - dpbroken[c]);
        }
    }
    if(chainedused == 0){
        chainedtransition += mindif;
    }
    dpchained[v] = 0;
    dpbroken[v] = 0;

    if(val[v] == -1 && S[depth] == M){
        if(depth < K) dpchained[v]++;
        if(depth < K){
            dpchained[v] += chainedtransition;
        } else if (depth == K){
            for(auto c : adj[v]){
                if(c == p) continue;
                dpchained[v] += dp[c];
            }
        } 

        if(depth == K) {
            dpbroken[v] = stsz[v];
        } else {
            dpbroken[v]++;
            for(auto c : adj[v]){
                if(c == p) continue;
                dpbroken[v] += dpbroken[c];
            }
            dpbroken[v] =min((ll) stsz[v], dpbroken[v]);

        }
    } else if(val[v] == -1) {
        if(depth < K) dpchained[v]++;
        if(depth < K){
            dpchained[v] += chainedtransition;
        } else if (depth == K){
            for(auto c : adj[v]){
                if(c == p) continue;
                dpchained[v] += dp[c];
            }
        }
        dpbroken[v] = 0;
    } else if(val[v] == S[depth]) {
        if(depth < K) {
            dpbroken[v]++;
            dpchained[v]++;
        }
        if(depth < K){
            dpchained[v] += chainedtransition;
            for(auto c : adj[v]){
                if(c == p) continue;
                dpbroken[v] += dpbroken[c];
            }
        } else {
            for(auto c : adj[v]){
                if(c == p) continue;
                dpchained[v] += dp[c];
            }
            dpbroken[v] = INF;
        }
    } else if(val[v] < S[depth]){
        dpbroken[v] = stsz[v];
        dpchained[v] = INF;
    } else {
        dpbroken[v] = 0;
        dpchained[v] = INF;
    }

    ll childways = 1;
    ll brokenways = 1;
    ll brokensum = 1;

    for(auto c : adj[v]){
        if(c == p) continue;
        childways = childways * ways[c] % MOD;
        if(depth < K){
            brokenways = brokenways * waysbroken[c] % MOD;
            brokensum += dpbroken[c];
        }
    }

    ll ctways = 0;
    if(depth < K){
        if(chainedused > 0){
            ll tot = 1;
            ll allbroken = 1;
            for(auto c : adj[v]){
                if(c == p) continue;
                ll opt = 0;
                ll bopt = 0;
                if(dpchained[c] <= dpbroken[c]) opt += wayschained[c];
                if(dpbroken[c] <= dpchained[c]){
                    opt += waysbroken[c];
                    bopt = waysbroken[c];
                }
                tot = tot * (opt % MOD) % MOD;
                allbroken = allbroken * bopt % MOD;
            }
            ctways = (tot - allbroken + MOD) % MOD;
        } else {
            ll a = 1; 
            ll b = 0; 
            for(auto c : adj[v]){
                if(c == p) continue;
                ll pick = 0;
                if(dpchained[c] - dpbroken[c] == mindif) pick = wayschained[c];
                b = (b * waysbroken[c] + a * pick) % MOD;
                a = a * waysbroken[c] % MOD;
            }
            ctways = b;
        }
    }

    if (depth == K){
        if(val[v] == -1){
            wayschained[v] = childways;
            if(S[depth] == M){
                waysbroken[v] = (M - 1) * fastexp(M, stszvar[v] - 1) % MOD;
            } else {
                waysbroken[v] = (M - S[depth]) * fastexp(M, stszvar[v] - 1) % MOD;
            }
        } else if (val[v] == S[depth]){
            wayschained[v] = childways;
            waysbroken[v] = 0;
        } else {
            wayschained[v] = 0;
            waysbroken[v] = fastexp(M, stszvar[v]);
        }
    } else {
        if(val[v] == -1){
            wayschained[v] = ctways;
            if(S[depth] == M){
                ll lessways = (M - 1) * fastexp(M, stszvar[v] - 1) % MOD;
                if(brokensum < stsz[v]){
                    waysbroken[v] = brokenways;
                } else if(brokensum == stsz[v]){
                    waysbroken[v] = (brokenways + lessways) % MOD;
                } else {
                    waysbroken[v] = lessways;
                }
            } else {
                waysbroken[v] = (M - S[depth]) * fastexp(M, stszvar[v] - 1) % MOD;
            }
        } else if (val[v] == S[depth]){
            wayschained[v] = ctways;
            waysbroken[v] = brokenways;
        } else {
            wayschained[v] = 0;
            waysbroken[v] = fastexp(M, stszvar[v]);
        }
    }

    waysbroken[v] %= MOD;
    wayschained[v] %= MOD;
}

int cost = 0;
ll waysloc = 1;

ll minways = 0;
int mincost = INF;

int main(){

    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    int C;
    cin >> C;

    cin >> N >> M >> K;

    val.resize(N + 1, 0);
    for(int i = 1; i <= N; i++){
        cin >> val[i];
    }

    S.resize(N + 1, 0);
    for(int i = 1; i <= K; i++){
        cin >> S[i];
    }

    adj.resize(N + 1);

    for(int i = 1; i <= N - 1; i++){
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }


    // cout << '\n';

    dfs(1, 0);
    // for(int i = 1; i <= N; i++){
    //     cout << i << ": ";
    //     cout << dp[i] << '\n';
    // }

    dfsbroken(1, 0);


    if(C == 2){
        cout << wayschained[1] << '\n';
        return 0;
    }

    cout << dpchained[1] + 1 << '\n';

    return 0;
}