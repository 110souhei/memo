#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../Graph/flow-with-lower-bounds.hpp"

// 出力: 「s-t 最大流 s-t 最小流 循環流 b-flow」(naive と同じ形式)
// 成功したときは edges の流量が上下限と流量保存 (free の頂点以外で 出る量 - 入る量 = want) を満たすか確かめる
template <typename Cap>
bool check(const FlowWithLowerBounds<Cap>& f, const vector<Cap>& want, int s, int t, Cap value) {
    int n = f.n;
    vector<Cap> net(n, 0);
    for (auto& e : f.edges) {
        if (e.flow < e.lo || e.flow > e.hi) return false;
        net[e.from] += e.flow, net[e.to] -= e.flow;
    }
    for (int v = 0; v < n; v++) {
        if (v != s && v != t && net[v] != want[v]) return false;
    }
    if (s >= 0 && net[s] != value) return false;
    return true;
}

template <typename Cap>
string solve(int n, int s, int t, const vector<Cap>& b, const vector<array<Cap, 4>>& es, mt19937_64& rng) {
    FlowWithLowerBounds<Cap> f(n);
    for (int i = 0; i < (int)es.size(); i++) {
        if (f.add_edge(es[i][0], es[i][1], es[i][2], es[i][3]) != i) puts("BAD id");
    }
    vector<Cap> zero(n, 0);
    string res;
    auto mx = f.max_flow(s, t);
    if (mx && !check(f, zero, s, t, *mx)) puts("BAD max_flow edges");
    // 失敗した計算のあとも、edges の流量は直前に成功したときのまま
    auto keep = f.edges;
    auto mn = f.min_flow(s, t);
    if (mn && !check(f, zero, s, t, *mn)) puts("BAD min_flow edges");
    if (!mn) {
        for (int i = 0; i < (int)keep.size(); i++) {
            if (keep[i].flow != f.edges[i].flow) puts("BAD kept flow");
        }
    }
    if (mx.has_value() != mn.has_value()) puts("BAD has_value");
    if (mx) {
        res += to_string(*mx) + " " + to_string(*mn);
        if (*mn > *mx) puts("BAD min > max");
        // b_flow で、s から F 出して t に F 入る流れは F が [min, max] にあるときだけある
        if (s != t) {
            Cap lo = *mn, hi = *mx;
            Cap F = lo + Cap(rng() % (unsigned long long)(hi - lo + 1));
            for (auto [x, ok] : vector<pair<Cap, bool>>{{lo - 1, false}, {lo, true}, {F, true}, {hi, true}, {hi + 1, false}}) {
                vector<Cap> c(n, 0);
                c[s] = x, c[t] = -x;
                bool r = f.b_flow(c);
                if (r != ok) puts("BAD b_flow range");
                if (r && !check(f, c, -1, -1, Cap(0))) puts("BAD b_flow range edges");
            }
        }
    } else {
        res += "NO NO";
    }
    bool c = f.circulation();
    if (c && !check(f, zero, -1, -1, Cap(0))) puts("BAD circulation edges");
    if (c && !mx) puts("BAD circulation but no s-t flow");
    bool bf = f.b_flow(b);
    if (bf && !check(f, b, -1, -1, Cap(0))) puts("BAD b_flow edges");
    res += string(c ? " YES" : " NO") + (bf ? " YES" : " NO");
    return res;
}

int main() {
    int T;
    cin >> T;
    mt19937_64 rng(1);
    while (T--) {
        int n, m, s, t;
        ll K;
        cin >> n >> m >> s >> t >> K;
        vector<ll> b(n);
        for (auto& x : b) cin >> x;
        vector<array<ll, 4>> es(m);
        for (auto& e : es) cin >> e[0] >> e[1] >> e[2] >> e[3];

        vector<ll> bK = b;
        for (auto& x : bK) x *= K;
        auto esK = es;
        for (auto& e : esK) e[2] *= K, e[3] *= K;
        string ans = solve<ll>(n, s, t, bK, esK, rng);
        puts(ans.c_str());

        if (K == 1) {
            vector<int> bi(b.begin(), b.end());
            vector<array<int, 4>> ei(m);
            for (int i = 0; i < m; i++) rep(j, 4) ei[i][j] = es[i][j];
            if (solve<int>(n, s, t, bi, ei, rng) != ans) puts("BAD int");
        }
    }
}
