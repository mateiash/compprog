#include <bits/stdc++.h>

#define ll long long

using namespace std;

typedef pair<ll, ll> ip;

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    ll n, a, b;
    cin >> a >> b >> n;

    vector<ip> employees;
    for(int i = 1; i <= n; i++){
        ip el;
        cin >> el.first;
        cin >> el.second;
        employees.push_back(el);
    }

    sort(employees.begin(), employees.end());

    vector<ll> ans(b + 1, 0);
    
    multiset<ll> smallestcosts;
    ll artsum = 0;
    ll sum = 0;
    for(int i = 0; i < n - a; i++){
        ll needed = i - (n - a - 1) + b; 
        artsum += employees[i].second;
        smallestcosts.insert(employees[i].second);
        sum += employees[i].second;
        while((ll)smallestcosts.size() > n - a - b){
            sum -= *prev(smallestcosts.end());
            smallestcosts.erase(prev(smallestcosts.end()));
        }

        if(needed > 0){
            ans[needed] += artsum - sum;
        }

    }
    smallestcosts.clear();
    artsum = 0;
    sum =0;
    for(int i = n - 1; i >= n - a - b; i--){
        ll needed = n - i - a;
        artsum += employees[i].second;
        smallestcosts.insert(employees[i].second - employees[i].first);
        sum += employees[i].second - employees[i].first;
        while((ll)smallestcosts.size() > a){
            sum -= *prev(smallestcosts.end());
            smallestcosts.erase(prev(smallestcosts.end()));
        }

        if(needed >= 0){
            ans[b - needed] += artsum - sum;
        }
    }
    ll ansfr = 0;
    for(auto el : ans){
        ansfr = max(ansfr, el);
    }
    cout << ansfr << '\n';

    return 0;
}