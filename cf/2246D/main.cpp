// i give up on this impl
#include <bits/stdc++.h>

#define ll long long
#define ull unsigned long long

using namespace std;

int precalc[100'005];

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    
    for(int i = 1; i <= 100'000; i++){
        if(i % 2) precalc[i] = precalc[i - 1] + 1;
        else precalc[i] = precalc[i/2] + 1;
    }
    
    int t;
    cin >> t;

    for(int cer = 0; cer < t; cer++){
        vector<int> a;
        int ans = 0;

        int n; cin >> n;

        for(int i = 1; i <= n; i++){
            int el; cin >> el;
            a.push_back(el);
            ans += precalc[el];
        }
        sort(a.begin(), a.end());

        int opps = 0;
        vector<int> apar;

        for(auto el : a){
            opps += el % 2;
            apar.push_back((el + 1)/2*2);
        }

        int localans = ans + opps;
        int last = apar[n - 1];
        for(int s = apar[n - 1]; s <= n + 1; s+=2){
            localans -= precalc[last]; 
            localans += precalc[s];
            
            ans = min(ans,
                localans - min(s))

            last = s;
        }


        // int remval = 0;
        // int remcnt = 0;
        // int localans = ans;
        // for(int s = apar[0]; s <= n + 1; s+=2){
        //     auto it = 
        //         --upper_bound(apar.begin(), 
        //         apar.end(), s);
            
        //     localans += 2*(it - apar.begin() + 1);
        //     localans -= remcnt*precalc[remval];
        //     localans += (it - apar.begin() + 1)*precalc[s];

        //     remval = s;
        //     remcnt = (it - apar.begin() + 1);
        //     ans = min(ans, localans);
        //     cout << localans << ' ' << s << '\n';
        // }

        cout << ans << '\n';

    }



    return 0;
}
