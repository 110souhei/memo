// 全ての組を辺にしてクラスカル法
#include <bits/stdc++.h>
using namespace std;

int main() {
    int T;
    cin >> T;
    while (T--) {
        int n;
        cin >> n;
        vector<long long> x(n), y(n);
        for (int i = 0; i < n; i++) cin >> x[i] >> y[i];
        vector<tuple<long long, int, int>> es;
        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) es.emplace_back(llabs(x[i] - x[j]) + llabs(y[i] - y[j]), i, j);
        }
        sort(es.begin(), es.end());
        vector<int> par(n);
        iota(par.begin(), par.end(), 0);
        function<int(int)> find = [&](int v) { return par[v] == v ? v : par[v] = find(par[v]); };
        long long cost = 0;
        for (auto [w, i, j] : es) {
            int a = find(i), b = find(j);
            if (a == b) continue;
            par[a] = b;
            cost += w;
        }
        printf("%lld\n", cost);
    }
}
