#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../Graph/two-sat.hpp"

// 充足可能なら YES (返った割り当てがすべての節を満たすかも確かめる)、不能なら NO
int main() {
    int T;
    cin >> T;
    while (T--) {
        int n, m;
        cin >> n >> m;
        TwoSat ts(n);
        vector<array<int, 4>> cs(m);
        for (auto& c : cs) {
            cin >> c[0] >> c[1] >> c[2] >> c[3];
            ts.add_clause(c[0], c[1], c[2], c[3]);
        }
        if (!ts.satisfiable()) {
            puts("NO");
            continue;
        }
        auto a = ts.answer();
        for (auto& c : cs) if (a[c[0]] != (bool)c[1] && a[c[2]] != (bool)c[3]) puts("BAD answer");
        puts("YES");
    }
}
