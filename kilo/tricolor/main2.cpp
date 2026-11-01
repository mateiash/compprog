#include <algorithm>
#include <bits/stdc++.h>

using namespace std;

#define ll long long

ifstream fin("tricolor.in");
ofstream fout("tricolor.out");

vector<vector<int>> adj;
vector<vector<int>> nadj;
vector<int> extra;
vector<int> children;

int superparent = 0;

void dfs(int n, int p){
    // cout << n << " entered" << endl;
    int child = -1;
    for(auto c : adj[n]){
        if(p == c) continue;
        child = c;
    }
    if(children[n] == 1){
        // cout << child << " going with extra" << endl;
        extra[child] += extra[n];
        dfs(child, n);
        return;
    }

    // cout << superparent << " sp ";
    // cout << "going to kids" << endl;
    nadj[n].push_back(superparent);
    nadj[superparent].push_back(n);
    
    for(auto c : adj[n]){
        if(p == c) continue;
        superparent = n;
        dfs(c, n);
    }
}

vector<vector<int>> dp; // cate albe expuse, cel mai bun scor
void dfsans(int n, int p){
    cout << "enter " << n;
    cout << " parent " << p;
    cout << endl;
    int kids = 0;
    for(auto c : nadj[n]) {
        if(c == p) continue;
        dfsans(c, n);

        kids++;
        if(kids == 1) {
            dp[n] = dp[c];
            continue;
        }

        vector<int> nou(dp[n].size(), -1);
        for(int i = 1; i <= n; i++){
            if(dp[c][i] == -1) continue;
            for(int j = n - i; j >= 1; j--){
                if(dp[n][j] == -1) continue;
                nou[j + i] = max(
                    nou[j + i],
                    dp[n][j] + dp[c][i]
                );
            }
        }
        dp[n] = nou;

    }

    if(extra[n]>=2){
        int maxv = -1;
        for(int i = 1; i <= n; i++){
            if(dp[n][i] == -1) continue;
            maxv = max(maxv, (i+1)*i/2 + dp[n][i]);
        }
        dp[n][1] = max(dp[n][1], maxv + extra[n] - 2); 
    } else {
        int ansl = 0;
        for(auto c : nadj[n]){
            if(c == p) continue;
            int loc = 0;
            for(int i = 1; i <= n; i++){
                if(dp[c][i] == -1)continue;
                loc = max(
                    loc,
                    dp[c][i] + i*(i+1)/2    
                );
            }
            ansl += loc;
        }
        dp[n][1] = max(dp[n][1], ansl);
    }   
    
    if(kids == 0){
        dp[n][1] = extra[n] - 1;
    }

    cout << n << ":\n";
    for(auto el : dp[n]){
        cout << el << ' ';
    } cout << '\n';
    cout.flush();
}

int main(){

    int t;
    fin >> t;

    for(int cer = 0; cer < t; cer++){
        int n;
        fin >> n;

        extra.clear();
        children.clear();
        adj.clear();
        nadj.clear();

        extra.resize(n + 1);
        children.resize(n + 1);
        fill(children.begin(), children.end(), -1);
        children[1] = 0;
        adj.resize(n + 1);
        nadj.resize(n + 1);
        fill(extra.begin(), extra.end(), 1);
        
        for(int i = 1; i <= n - 1; i++){
            int a,b;
            fin >> a >> b;

            children[a]++; children[b]++;
            adj[a].push_back(b);
            adj[b].push_back(a);
        }
        superparent = 0;
        dfs(1, 0);
        // for(int i = 1; i <= n; i++){
        //     cout << i << ": ";
        //     cout << extra[i] << '\n';
        // }
        cout << "nadj\n";
        for(int i = 0; i <= n; i++){
            cout << i << ": ";
            for(auto el : nadj[i]){
                cout << el << ' ';
            }
            cout << '\n';
        }
        
        dp.clear();
        dp.resize(n + 1, vector<int>(n + 1, -1));

        dfsans(*nadj[0].begin(), 0);

        fout << dp[*nadj[0].begin()][1] << '\n';

    }

    return 0;
}