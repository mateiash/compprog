#include <bits/stdc++.h>

using namespace std;

#define ll long long

ifstream fin("tris.in");
ofstream fout("tris.out");

int main(){
    int a, b, c, d;
    fin >> a >> b >> c >> d;

    if(d % 2 == 0){
        int bl = a + 2 * b + 3 * c;
        int inal = d + 1;
        int lat = 4 + (bl - 4/2);
        
        cout << inal << ' ' << lat << '\n';
    }

    return 0;
}