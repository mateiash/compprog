#include <bits/stdc++.h>

#define ll long long

using namespace std;

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    for(int cer = 0; cer < t; cer++){
        ll k, n;
        cin >> n >> k;
        ll removing = 1;
        vector<ll> bitshad;
        ll ans = 0;

        ll start = 1;
        while(true){
            // cout << start << ' ' << removing << "debug \n";
            if(n==1){
                ans = start;
                break;
            }
            ll removed = (n + !removing)/2;
            if(k <= removed){
                ans = (start + removing + (k-1)*2);
                //if(ans > n - (1-start)) ans = start;
                break;
            }
            
            bitshad.push_back(1 -(start + removing)%2);
            if(start == 1){
                if(n % 2 == 1){
                    if(removing == 1){
                        start = 0;
                        removing = 0;
                    } else {
                        start = 1;
                        removing = 1;
                    }
                } else {
                    if(removing == 1){
                        start = 0;
                        removing = 1;
                    } else {
                        start = 1;
                        removing = 1;
                    }
                }
            } else {
                if(n % 2 == 1){
                    if(removing == 1){
                        start = 0;
                        removing = 0;
                    }else{
                        start = 0;
                        removing = 1;
                    }
                } else {
                    if(removing == 1){
                        start = 0;
                        removing = 1;
                    } else {
                        start = 0;
                        removing = 0;
                    }
                }
            }
            n-=removed;
            k -= removed;
        }

        while(bitshad.empty() == false){
            ans = ans * 2 + bitshad.back();
            bitshad.pop_back();
        }

        cout << ans << '\n';
    }

    return 0;
}