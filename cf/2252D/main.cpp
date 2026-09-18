#include <bits/stdc++.h>

#define ll long long
#define ull unsigned long long

using namespace std;

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    for(int cer = 0; cer < t; cer++){
        ll n;
        cin >> n;

        list<ll> v;

        for(int i = 1; i <= n; i++){
            ll el; cin >> el;
            v.push_back(el);
        }

        cout << *v.begin() << ' ';

        while(v.size() > 1){
            
            ll start = *v.begin();
            vector<ll> diff;
            diff.push_back(*(++v.begin()) - *v.begin());
            auto it = next(next(v.begin()));

            while(abs(*it - *prev(prev(it))) % 2 == 0 && it != v.end()){
                diff.push_back(*it - *(prev(it)));
                it++;
            }
            it--;
            auto iit = v.begin();
            while(iit != it) {
                iit = v.erase(iit);

            }

            ll last = start;
            //cout << start << ' ';
            sort(diff.begin(), diff.end());
            for(auto el : diff){
                cout << last + el << ' '; cout.flush();
                last = last + el;
            }
        }

        cout << '\n';
    }

    return 0;
}
