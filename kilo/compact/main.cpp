#include <algorithm>
#include <bits/stdc++.h>
#include <utility>

using namespace std;

#define ll long long

ifstream fin("compact.in");
ofstream fout("compact.out");

int v[1'000'005];

typedef pair<int, int> ip;
typedef pair<ip, ip> pp;

int main(){

    int N, M;
    fin >> N >> M;

    vector<int> posmax(M + 1);

    for(int i = 1; i <= N; i++){
        fin >> v[i];
        posmax[v[i]] = i;
    }

    vector<pp> bucati{{{0,0},{0,0}}};

    int point = 1;
    while(point < N + 1){
        int ma = -1;
        int mi = 999'999'999;
        int s = point;
        for(int i = point; i <= point; i++){
            point = max(point, posmax[v[i]]);
            ma = max(ma, v[i]);
            mi = min(mi, v[i]);
        }
        bucati.push_back({
            {mi, ma},
            {s, point}
        });
        point++;
    }

    set<ip> inceputuri;
    vector<ip> pentrulista;
    for(int ind = 1; ind < (ll)bucati.size(); ind++){
        auto el = bucati[ind];
        inceputuri.insert({el.first.first, ind});
        pentrulista.push_back({el.second.first, ind});
    }
    sort(pentrulista.begin(), pentrulista.end());

    list<int> ordinev;
    vector<list<int>::iterator> itlist(bucati.size() + 1);

    for(auto el : pentrulista){
        ordinev.push_back(el.second);
        itlist[el.second] = --(ordinev.end());
    }

    point = inceputuri.begin()->first;
    while(true){
        ip searchobj = {point, -1};

        auto it = inceputuri.lower_bound(searchobj);
        
        vector<int> ids;
        bool semafor = 0;
        int initend = bucati[it->second].first.second;
        while(true){
            ids.clear();
            it = inceputuri.lower_bound(searchobj);
            auto itfor = next(it);
            if(itfor == inceputuri.end() || itfor->first >= initend) break;

            semafor = 1;
            int startid = it->second;
            int mergedid = itfor->second;

            int startstart = bucati[startid].second.first;
            int mergedstart = bucati[mergedid].second.first;

            auto lists = itlist[startid];
            auto liste = itlist[mergedid];

            if(startstart > mergedstart){
                swap(lists, liste);
            }

            auto currit = lists;
            auto stopit = next(liste);
            while(currit != stopit){
                int id = *currit;
                if(id == startid) {
                    currit++;
                    continue;
                }
                ids.push_back(id);

                currit = ordinev.erase(currit);
                bucati[startid] = {
                    {min(bucati[startid].first.first, bucati[id].first.first), 
                            max(bucati[startid].first.second, bucati[id].first.second)},
                    {min(bucati[startid].second.first, bucati[id].second.first), 
                            max(bucati[startid].second.second, bucati[id].second.second)}
                };


            }
            for(auto id : ids){
                inceputuri.erase({bucati[id].first.first, id});
            }

        }

        if(semafor == 0){
            if(next(inceputuri.lower_bound(searchobj)) == inceputuri.end()){
                break;
            } point = next(inceputuri.lower_bound(searchobj))->first;
            continue;
        }
        int whateverid = it->second;

        inceputuri.erase({point, whateverid});
        inceputuri.insert({bucati[whateverid].first.first, whateverid});

        point = bucati[whateverid].first.first;

        
    }

    fout << ordinev.size() << '\n';
    for(auto el : ordinev){
        fout << bucati[el].second.second << ' ';
    } fout << '\n';

    return 0;
}