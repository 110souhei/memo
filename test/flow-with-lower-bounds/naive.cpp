// 各辺の流量を [lo, hi] の範囲で全部試す
// 出力: 「s-t 最大流 s-t 最小流 循環流 b-flow」(なければ NO / あれば YES)。流量は K 倍して出す
#include <bits/stdc++.h>
using namespace std;

int n, m, s, t;
vector<array<int, 4>> es;
vector<int> b, net;
bool found_st, found_circ, found_b;
int mx, mn;

void rec(int i) {
    if (i == m) {
        bool st = true, circ = true, bf = true;
        for (int v = 0; v < n; v++) {
            if (net[v] != 0) circ = false;
            if (net[v] != b[v]) bf = false;
            if (v != s && v != t && net[v] != 0) st = false;
        }
        found_circ |= circ;
        found_b |= bf;
        if (st) {
            if (!found_st) mx = mn = net[s];
            found_st = true;
            mx = max(mx, net[s]);
            mn = min(mn, net[s]);
        }
        return;
    }
    auto [u, v, lo, hi] = es[i];
    for (int x = lo; x <= hi; x++) {
        net[u] += x, net[v] -= x;
        rec(i + 1);
        net[u] -= x, net[v] += x;
    }
}

int main() {
    int T;
    cin >> T;
    while (T--) {
        long long K;
        cin >> n >> m >> s >> t >> K;
        b.assign(n, 0);
        for (auto& x : b) cin >> x;
        es.resize(m);
        for (auto& e : es) cin >> e[0] >> e[1] >> e[2] >> e[3];
        net.assign(n, 0);
        found_st = found_circ = found_b = false;
        rec(0);
        if (found_st) printf("%lld %lld", mx * K, mn * K);
        else printf("NO NO");
        printf(" %s %s\n", found_circ ? "YES" : "NO", found_b ? "YES" : "NO");
    }
}
