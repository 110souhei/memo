// 順列を辞書順に全部試し、すべての辺が前から後ろを向く最初のもの
#include <bits/stdc++.h>
using namespace std;

int main() {
    int T;
    cin >> T;
    while (T--) {
        int n, m;
        cin >> n >> m;
        vector<pair<int, int>> es(m);
        for (auto& [u, v] : es) cin >> u >> v;
        vector<int> p(n), pos(n);
        iota(p.begin(), p.end(), 0);
        bool found = false;
        do {
            for (int i = 0; i < n; i++) pos[p[i]] = i;
            bool ok = true;
            for (auto [u, v] : es) if (pos[u] >= pos[v]) ok = false;
            if (ok) {
                found = true;
                break;
            }
        } while (next_permutation(p.begin(), p.end()));
        if (!found) puts("-1");
        else {
            for (int v : p) printf("%d ", v);
            printf("\n");
        }
    }
}
