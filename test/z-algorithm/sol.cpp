#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../String/z-algorithm.hpp"

// string と vector<int> の両方で z を出す (同じになるはず)
int main() {
    int T;
    cin >> T;
    while (T--) {
        string s;
        cin >> s;
        if (s == "-") s = "";
        auto z = z_algorithm(s);
        vector<int> v(s.begin(), s.end());
        if (z_algorithm(v) != z) puts("BAD vector");
        printf("%d:", (int)z.size());
        for (int x : z) printf(" %d", x);
        printf("\n");
    }
}
