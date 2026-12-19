#include <deque>
#pragma GCC optimize "Ofast"
#include <bits/stdc++.h>

using namespace std;

#define ll long long

ifstream fin("takara.in");
ofstream fout("takara.out");

ll cost[5'005][5'005];
ll v[5'005];

typedef pair<ll, ll> ip;

int main(){

    ll N;
    fin >> N;

    for(ll i = 1; i <= N; i++){
        fin >> v[i];
    }

    vector<deque<ip>> intstanga(N + 1);
    vector<deque<ip>> intdreapta(N + 1);

    vector<ll> ind(N + 1);

    for(ll r = 1; r <= N; r++){
        cost[r][r] = 0;
        cost[r - 1][r] = min(v[r - 1], v[r]);
        ind[r] = r;

        intdreapta[r].push_back({v[r - 1], r - 1});

        for(ll l = r - 2; l >= 1; l--){
            cost[l][r] = min(
                    v[l] + cost[l + 1][r],
                    v[r] + cost[l][r - 1]
                );

            while(intstanga[l].empty() == false && 
            intstanga[l].back().first >= cost[l][r-2] + v[r - 1]){

                intstanga[l].pop_back();

            }
            intstanga[l].push_back({cost[l][r-2] + v[r - 1], r - 1});

            // ind e ultima pozitie pe care se mai foloseste aintul
                
            while(ind[l] < r - 1 && cost[l][ind[l] + 1 - 1] < cost[ind[l] + 1 + 1][r]){
                
                ind[l]++;
                if(intstanga[l].begin() -> second == ind[l])
                intstanga[l].pop_front();
            }

            if(intstanga[l].empty() == false)
                cost[l][r] = min(cost[l][r], intstanga[l].begin()->first);

            while(intdreapta[r].empty() == false && intdreapta[r].back().second > ind[l]){
                intdreapta[r].pop_back();
            }
            
            if(intdreapta[r].empty() == false)
                cost[l][r] = min(cost[l][r],
                    intdreapta[r].back().first
                );
            
            // update(1, 1, N, l, v[l] + cost[l + 1][r]);
        
            while(intdreapta[r].empty() == false && 
            intdreapta[r].front().first >= v[l] + cost[l + 1][r]){
                intdreapta[r].pop_front();
            }

            intdreapta[r].push_front({v[l] + cost[l + 1][r], l});
            

        }
    }

    // for(ll l = 1; l <= N; l++){
    //     for(ll r = l; r <= N; r++){
    //         cout << cost[l][r] << ' ';
    //     }
    //     cout << '\n';
    // }

    fout << cost[1][N] << '\n';


    return 0;
}