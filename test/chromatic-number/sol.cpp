#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../Graph/graph-template.hpp"
#include "../../Graph/chromatic-number.hpp"

// 出力: 彩色数 (自己ループがあれば -1)
int main() {
    int T;
    cin >> T;
    while (T--) {
        int n, m;
        cin >> n >> m;
        Graph<int> g(n);
        rep(i, m) {
            int u, v;
            cin >> u >> v;
            g.add_edge(u, v);
        }
        printf("%d\n", chromatic_number(g));
    }
}
