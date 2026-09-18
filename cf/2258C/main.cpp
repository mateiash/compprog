#include <bits/stdc++.h>

#define ll long long
#define ull unsigned long long

using namespace std;

typedef pair<int, int> ip;

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    for(int cer = 0; cer < t; cer++){
        int n; cin >> n;
        set<int> av;
        for(int i = 1; i <= n; i++){
            av.insert(i);
        }

        while(av.size() > 2){
            auto it = av.begin();
            int a = *(it++);
            int b = *(it++);
            int c = *(it++);

            int va, vb, vc;
            

        }

    }


    return 0;
}
