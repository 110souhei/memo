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
#include "../../Graph/dijkstra.hpp"
#include "../../Graph/bellman-ford.hpp"
#include "../../Graph/warshall-floyd.hpp"

// Graph::read で読み、負の辺がなければ dijkstra と warshall_floyd、いつも bellman_ford の結果を出す
void print(const vector<ll>& d) {
    for (ll x : d) {
        if (x == numeric_limits<ll>::max()) printf("INF ");
        else if (x == numeric_limits<ll>::lowest()) printf("-INF ");
        else printf("%lld ", x);
    }
    printf("\n");
}

int main() {
    int T;
    cin >> T;
    while (T--) {
        int n, m, s, neg, directed;
        cin >> n >> m >> s >> neg >> directed;
        Graph<ll> G(n);
        G.read(m, -1, true, directed);
        if (G.size() != n || G.es != m) puts("BAD read");
        if (!neg) {
            auto d = dijkstra(G, s);
            print(d);
            if (dijkstra(G, n, s) != d) puts("BAD overload");
            auto w = adjacency_matrix(G, numeric_limits<ll>::max());
            warshall_floyd(w, numeric_limits<ll>::max());
            for (auto& r : w) print(r);
        }
        auto b = bellman_ford(G, s);
        print(b);
        if (bellman_ford(G, n, s) != b) puts("BAD overload");
    }
}
