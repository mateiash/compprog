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

        vector<ll> v = {0};
        vector<ll> sp = {0};

        for(int i = 1; i <= n; i++){
            ll el; cin >> el;

            v.push_back(el);
            sp.push_back(sp.back() + el);

        }

        ll l = 1;
        ll r = n;

        ll sum = v[1] + v[n];
        ll ans = 0;
        while(true){
        //    cout << l << ' ' << r << ' ' << sum << endl;
            ll sum1 = sp[r - 1] - sp[0]; // adauga r-1
            ll sum2 = sp[n] - sp[l]; // adauga l + 1

            if(sum1 > sum2){
                if(sum + v[r-1] < sum1){
                    sum += v[r-1];
                    r--;
                    continue;
                } else {
                    // cout << sum1 << ' ' << sum << " yk\n";
                    ans = max(sum1, sum);
                    break;
                }
            } else {
                if(sum + v[l+1] < sum2){
                    sum += v[l+1];
                    l++;
                    continue;
                } else {
                    // cout << sum2 << ' ' << sum << " ik\n";
                    ans = max(sum2, sum);
                    break;
                }

            }
        }
        // cout << "ans: ";
        cout << ans << '\n';

    }

    return 0;
}
