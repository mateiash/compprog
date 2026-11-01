#include <bits/stdc++.h>
#include <climits>
#include <fstream>

using namespace std;

#define ll long long

ifstream fin("loop.in");
ofstream fout("loop.out");

ll const PRETTY_BIG = LLONG_MAX/2 - 67;
ll const PRETTY_SMALL = -(LLONG_MAX/2 - 67);
ll const MOD = 1'000'000'007;

int dispr[4] = {0, 0, 1, -1};
int dispc[4] = {1, -1, 0, 0};

typedef pair<int, int> ip;


int main(){

    int N, M; fin >> N >> M;
    int r1, c1;
    fin >> r1 >> c1;
    int r2, c2;
    fin >> r2 >> c2;

    vector<vector<bool>> mat(N + 1, vector<bool>(M + 1, 0));
    for(int r = 1; r <= N; r++){
        for(int c = 1; c <= M; c++){
            char ch; fin >> ch;
            if(ch == '1')
                mat[r][c] = 1;
        }
    }

    if(c1 > c2){
        for(auto &v : mat){
            reverse(next(v.begin()), v.end());
        }
        c1 = M - c1 + 1;
        c2 = M - c2 + 1;

    }
    if(r1 > r2){
        reverse(next(mat.begin()), mat.end());
        r1 = N - r1 + 1;
        r2 = N - r2 + 1;

    }


    int dr = r2 - r1;
    int dc = c2 - c1;

    int div = gcd(dr, dc);

    int extraleft = c1 - 1; int extraright = M - c2;
    int extraup = r1 - 1; int extradown = N - r2;

    vector<int> divs;
    for(int d = 1; d * d <= div; d++){
        if(div % d) continue;
        if(div / d == d) divs.push_back(d);
        else {
            divs.push_back(d);
            divs.push_back(div / d);
        }
    }

    vector<ip> ans;
    
    for(auto d : divs){
        //fout << d << '\n';

        vector<vector<ll>> matlocal(dr/d + 1 + extraup + extradown + 1, 
            vector<ll>(dc/d + 1 + extraleft + extraright + 1, PRETTY_BIG));
        //fout << matlocal.size() - 1 << ' ' << matlocal[0].size() - 1 << '\n';
        
        vector<vector<int>> mat2(N + 1, vector<int>(M + 1, INT_MAX/2));

        for(int r = N; r >= 1; r--){
            for(int c = M; c >= 1; c--){
                if(r + (dr/d) <= N && c + (dc/d) <= M 
                    // && r + (dr/d) < (d - 1) * dr/d + (ll)matlocal.size() 
                    // && c + (dc/d) < (d - 1) * dc/d + (ll)matlocal[0].size()
                ){
                    mat2[r][c] = mat2[r + dr/d][c + dc/d] + 1;
                }
                
                if(mat[r][c] == 1){
                    mat2[r][c] = 0;
                }

                if(r < (ll)matlocal.size() && c < (ll)matlocal[0].size()){
                    if(mat2[r][c] < d){
                        matlocal[r][c] = PRETTY_SMALL;
                    }
                }
            }
        }

        // for(int r = 1; r < (ll)matlocal.size(); r++){
        //     for(int c = 1; c < (ll)matlocal[0].size(); c++){
        //         for(int add = 0; add < d; add++){
        //             if(mat[add * (dr/d) + r][add * (dc/d) + c]){
        //                 matlocal[r][c] = PRETTY_SMALL;
        //             }   
        //         }
        //     }
        // }

        // for(int r = 1; r < (ll)matlocal.size(); r++){
        //     for(int c = 1; c < (ll)matlocal[0].size(); c++){
        //         if(matlocal[r][c] == PRETTY_BIG) {
        //             fout << '0';
        //             continue;
        //         }
        //         fout << 1;
        //     } fout << '\n';
        // }
        // fout.flush();
        deque<ip> q;
        vector<vector<ll>> moduri(dr/d + 1 + extraup + extradown + 1, 
            vector<ll>(dc/d + 1 + extraleft + extraright + 1, 0));
        
        q.push_back({r1, c1});
        moduri[r1][c1] = 1;
        matlocal[r1][c1] = 0;

        while(!q.empty()){
            ip top = q.front();
            q.pop_front();

            for(int i = 0; i < 4; i++){
                int nr = top.first + dispr[i];
                int nc = top.second + dispc[i];

                if(nr < 1 || nr >= (ll)matlocal.size()) continue;
                if(nc < 1 || nc >= (ll)matlocal[0].size()) continue;
                if(matlocal[nr][nc] == PRETTY_SMALL) continue;

                if(matlocal[nr][nc] == matlocal[top.first][top.second] + 1){
                    moduri[nr][nc] += moduri[top.first][top.second];
                    moduri[nr][nc] %= MOD;
                }

                if(matlocal[nr][nc] > matlocal[top.first][top.second] + 1){
                    moduri[nr][nc] = moduri[top.first][top.second];
                    matlocal[nr][nc] = matlocal[top.first][top.second] + 1;
                    q.push_back({nr, nc});
                }

                
            }

        }

        if(matlocal[r1 + dr/d][c1 + dc/d] == PRETTY_BIG) continue;
        if(matlocal[r1 + dr/d][c1 + dc/d] == PRETTY_SMALL) continue;

        ans.push_back({d, moduri[r1 + dr/d][c1 + dc/d]});
        //fout << d << ' ' << moduri[r1 + dr/d][c1 + dc/d] << '\n';
        //fout << matlocal[r1 + dr/d][c1 + dc/d] << " dist\n";
        //fout << '\n';
        
    } 

    sort(ans.begin(), ans.end());
    fout << ans.size() << '\n';
    for(auto [d, m] : ans){
        fout << d << ' ' << m << '\n';
    }


    return 0;
}