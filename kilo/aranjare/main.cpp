#include <algorithm>
#include <bits/stdc++.h>
#include <functional>

using namespace std;

#define ll long long

ifstream fin("aranjare.in");
ofstream fout("aranjare.out");

typedef pair<int, int> ip;

int temp[10'005];

int main(){
    /*
    ofstream tout("test.in");
    tout << "10000\n";
    for(int i = 10000; i >= 1; i--){
        tout << i << ' ';
    } tout << '\n';
    */
    int N;
    fin >> N;

    vector<int> start;

    for(int i = 1; i <= N; i++){
        int el; fin >> el;
        start.push_back(el);
    }

    reverse(start.begin(), start.end());

    vector<ip> ans;

    while(true){
        int last = N + 1;
        int sorted = true;

        for(auto el : start){
            if(el > last) sorted = false;
            last = el;
        }

        if(sorted) break;
        vector<int> seqe; last = N + 1;
        int i = 0;
        for(auto el : start){
            if(el > last) seqe.push_back(i);
            last = el;
            i++;
        } seqe.push_back(N);

        reverse(seqe.begin(), seqe.end());

        vector<int> nstart;
        int last_start = 0;
        while(seqe.size() >= 2){
            int f = seqe.back(); seqe.pop_back();
            int s = seqe.back(); seqe.pop_back();      
            
            for(int i = last_start; i < s; i++){
                temp[i - last_start] = start[i];
            }

            deque<int> sq;
            deque<int> fq;
            for(int i = last_start; i < f; i++){
                ans.push_back({0, 2});
                fq.push_back(start[i]);
            }
            
            for(int i = last_start; i < f; i++){
                ans.push_back({2, 1});
            }
            
            for(int i = f; i < s; i++){
                sq.push_back(start[i]);
            }
            
            while(!sq.empty() || !fq.empty()){
                if(sq.empty()) {
                    ans.push_back({1, 2});
                    fq.pop_front();
                    continue;
                }
                if(fq.empty()){
                    ans.push_back({0, 2});
                    sq.pop_front();
                    continue;
                }
                if(sq.front() > fq.front()){
                    ans.push_back({0, 2});
                    sq.pop_front();
                } else {
                    ans.push_back({1, 2});
                    fq.pop_front();
                }
            
            }

            sort(temp, temp + s - last_start, greater<int>());
            for(int i = 0; i < s - last_start; i++){
                nstart.push_back(temp[i]);
            }

            last_start = s;

        }

        while(seqe.size() >= 1){
            int s = seqe.back(); seqe.pop_back();

            for(int i = last_start; i < s; i++){
                temp[i - last_start] = start[i];
                ans.push_back({0, 2});
            }

            sort(temp, temp + s - last_start, greater<int>());
            for(int i = 0; i < s - last_start; i++){
                nstart.push_back(temp[i]);
            }

            last_start = s;
        }

        for(int i = 0; i < N; i++){
            ans.push_back({2, 0});
        }
        /*
        for(auto el : nstart){
            cout << el << ' ';
        }
        cout << '\n';
        */
        start = nstart;


    }

    fout << 2 << ' ' << ans.size() << '\n';

    for(auto p : ans)
        fout << p.first << ' ' << p.second << '\n';


    return 0;
}