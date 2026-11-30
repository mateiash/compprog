#include <bits/stdc++.h>

using namespace std;

#define ll long long

ifstream fin("influencer.in");
ofstream fout("influencer.out");

ll const MOD = 1'000'000'007;

ll N, M;

struct pod {
    ll a, b;
};

bool cmp(const pod& p1, const pod& p2){
    if(p1.b != p2.b)
        return p1.b < p2.b;
    return p1. a > p2.a;
}

ll pow2[1'000'005];

ll modulete(ll muchii){
    return (pow2[muchii] * 2 - 1 + muchii) % MOD; 
}

ll seg[1'000'005];

ll aib[1'000'005];

ll lsb(ll x){
    return x & (-x);
}

void update(ll pos, ll val){
    pos++;
    while(pos < 1'000'005){
        aib[pos] += val;
        pos += lsb(pos);
    }
}

ll query(ll pos) {
    pos++;
    ll r = 0;
    while(pos > 0){
        r += aib[pos];
        pos -= lsb(pos);
    }
    return r;
}

int main(){

    fin >> N >> M;

    pow2[0] = 1;
    for(int i = 1; i <= N; i++){
        pow2[i] = pow2[i-1]*2 % MOD;
    }    

    vector<pod> pairs;
    for(int i = 1; i <= M; i++){
        ll a, b;
        fin >> a >> b;

        pairs.push_back({
            min(a, b), 
            max(a, b)});
    
        seg[min(a,b)]++;
        seg[max(a,b)]--;
    }

    ll muchiiramase = N - 1;

    ll crcnt = 0;
    for(int i = 0; i < N - 1; i++){
        crcnt += seg[i];
        if(crcnt > 0){
            muchiiramase--;
        }   
    }

    //cout << muchiiramase << " ramase\n";

    ll mul = 1;
    sort(pairs.begin(), pairs.end(), cmp);
    for(auto el : pairs){
        // cout << el.a << ' ' << el.b << '\n';
        // cout << el.b - el.a - (
        //     query(el.b - 1) - query(el.a - 1) 
        // ) << " lunigme\n";
        // cout << modulete(el.b - el.a - (
        //     query(el.b - 1) - query(el.a - 1) 
        // )) << '\n';
        

        mul = mul * modulete(el.b - el.a - (
            query(el.b - 1) - query(el.a - 1) 
        )) % MOD;
        update(el.a, el.b - el.a - (
            query(el.b - 1) - query(el.a - 1)));

        //cout << query(7) << " dnd\n";

    }

    ll ans = 0;

    // B
    ans += 
        mul * modulete(muchiiramase);

    // N 
    ans += 
        mul;
        
    // R
    ans += 
        mul * pow2[muchiiramase];
    
    // L
    ans += 
        mul * pow2[muchiiramase];
    
    fout << ans % MOD << '\n';


    return 0;
}