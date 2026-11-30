#include <bits/stdc++.h>
#include <climits>
#include <deque>

using namespace std;

#define ll long long

const int INF = INT_MAX/2;

int N, M, K; 

vector<vector<int>> adj;

vector<int> val;
vector<int> S;


int depths[200'005];
int depth = 0;
void dfs(int v, int p){
    depth++;
    depths[v] = depth;
    
    if(val[v] == -1){
        if(depth <= K) val[v] = S[depth];
        else val[v] = M;
    }
    
    for(auto c : adj[v]){
        if(c == p) continue;
        dfs(c, v);
    }
    depth--;
}

int under = 0;

deque<int> st;
int firstbigger = INF;
int firstsmaller = INF;
void dfsc1(int v, int p){
    st.push_back(val[v]);
    cout << v << ": ";
    for(auto el : st){
        cout << el << ' ';
    }cout << '\n';
    
    if(val[v] > S[depths[v]] && firstbigger == INF){
        firstbigger = depths[v];
    }
    if(val[v] < S[depths[v]] && firstsmaller == INF){
        firstsmaller = depths[v];
    }


    if(firstsmaller < firstbigger){
        under++;
        cout << "smaller\n";
    } else if (firstsmaller == firstbigger && depths[v] < K){
        under++;
        cout << "smaller\n";
    } 

    for(auto c : adj[v]){
        if(c == p) continue;
        dfsc1(c, v);
    }
    st.pop_back();

    if(firstbigger == depths[v]) firstbigger = INF;
    if(firstsmaller == depths[v]) firstsmaller = INF;

}


int main(){

    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    int C;
    cin >> C;

    if(C == 2){
        cout << ":(\n";
        return 0;
    }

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
    }
    cout << '\n';
    dfs(1, 0);
    for(int i = 1; i <= N; i++){
        cout << val[i] << ' '; 
    } cout << '\n';
    for(int i = 1; i <= N; i++){
        cout << S[i] << ' '; 
    } cout << '\n';
    dfsc1(1, 0);

    
    cout << under << '\n';

    return 0;
}