#include <bits/stdc++.h>
#include <ios>

#define ll long long
#define ull unsigned long long

using namespace std;

ll n, k;
ll target;

vector<int> lcnt(31);

ll sqsum;
ll sum;

bool found;

void bt(int at){
    for(int i = 0; i <= 30; i++){
        if(found) return;
        //cout << "at " << at << "; " << i << '\n';
        lcnt[at] = i;
        sum += i*at;
        sqsum += i*at*at;
        //cout << sum << " " << sqsum << '\n';

        if(sum == n && sqsum == target){
            found = 1;
            return;
        }

        if(sum > n || sqsum > target || 
            at > n - sum || at*at > target - sqsum) {
            lcnt[at] = 0;
            sum -= i*at;
            sqsum -= i*at*at;
            return;
        }

        if(at < 30) bt(at + 1);
        if(found) return;

        sum -= i*at;
        sqsum -= i*at*at;


    }
}

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    for(int cer = 0; cer < t; cer++){
        found = 0;
        sum = 0;
        sqsum = 0;
        cin >> n >> k;

        target = n*(n) - 2*k;

        lcnt.clear();
        lcnt.resize(31, 0);

        bt(1);

        if(found) {
            // cout << "found\n";
        } else {
            cout << "0\n";
            continue;
        };

        
        vector<vector<int>> p;

        vector<int> values;
        for(int i = 1; i <= n; i++){
            values.push_back(i);
        }

        // for(int i = 1; i <= 30; i++){
        //     cout << lcnt[i] << ' ';
        // } cout << '\n';

        for(int i = 1; i <= 30; i++){
            for(int j = 0; j < lcnt[i]; j++){
                p.push_back({});
                for(int k = 0; k < i; k++){
                    p.back().push_back(values.back());
                    values.pop_back();
                }
                reverse(p.back().begin(), p.back().end());
                
            }
        }

        for(auto v: p){
            for(auto el : v){
                cout << el << ' ';
            }
        }
        cout << '\n';




    }

    return 0;
}
