#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../Math/count-spanning-trees.hpp"

int main() {
    int T;
    scanf("%d", &T);
    while (T--) {
        int n, m;
        scanf("%d %d", &n, &m);
        vector<pair<int, int>> e(m);
        for (auto& [u, v] : e) scanf("%d %d", &u, &v);
        printf("%lld\n", count_spanning_trees(n, e));
    }
}
