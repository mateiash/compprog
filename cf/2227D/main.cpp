#include <bits/stdc++.h>

#define ll long long
#define ull unsigned long long

using namespace std;

int a[100'005];

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    for(int cer = 0; cer < t; cer++){
        int n; cin >> n;
        
        vector<int> zeros;
        for(int i = 1; i <= n; i++){
            cin >> a[i];
            if(a[i] == 0) zeros.push_back(i);
        }

        
    }

    return 0;
}
