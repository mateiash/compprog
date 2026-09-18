#include <bits/stdc++.h>

#define ll long long
#define ull unsigned long long

using namespace std;

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    int P, T;
    cin >> P >> T;
    
    for(int cer = 1; cer <= T; cer++){
        int N, K;
        cin >> N >> K;
        
        ll target = (1 << K) - 1;
        
        vector<ll> prefixe = {0};
        ll curr = 0;
        
        for(int i = 1; i <= N; i++){
            string str; cin >> str;
            
            ll el = 0;
            for(int j = 0; j < K; j++){
                if(str[j] == '1')
                    el += 1 << j;
            }
            
            curr |= el;
            
            if(curr == target){
                prefixe.push_back(
                    prefixe.back() + 1
                );
                curr = 0;
            } else
                prefixe.push_back(
                    prefixe.back()
                );
            
        }
        /*
        for(auto el : prefixe)
            cout << el << ' ';
        cout << '\n';    
        */
        cout << prefixe.back() << '\n';
    }

    return 0;
}