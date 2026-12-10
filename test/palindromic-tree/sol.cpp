#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../String/palindromic-tree.hpp"

// 出力: 異なる回文の数 / 位置ごとの最長回文接尾辞の長さ / 回文ごとの「回文:出現回数」(辞書順)
int main() {
    int T;
    cin >> T;
    while (T--) {
        string s;
        cin >> s;
        PalindromicTree<3> pt(s);
        printf("%d\n", pt.size() - 2);
        rep(i, (int)s.size()) printf("%d ", pt.len[pt.suf[i]]);
        printf("\n");
        auto occ = pt.occurrences();
        // 頂点の回文は、その頂点が最長回文接尾辞になった位置から取り出す
        vector<string> pal(pt.size());
        rep(i, (int)s.size()) {
            int v = pt.suf[i];
            pal[v] = s.substr(i - pt.len[v] + 1, pt.len[v]);
        }
        pal[1] = "";
        for (int v = 2; v < pt.size(); v++) {
            int p = pt.par[v];
            if (pt.len[v] != pt.len[p] + 2) puts("BAD par len");
            if (p >= 1 && pal[v].substr(1, pt.len[v] - 2) != pal[p]) puts("BAD par");
            if (pt.to[p][pal[v][0] - 'a'] != v) puts("BAD to");
        }
        vector<pair<string, ll>> out;
        for (int v = 2; v < pt.size(); v++) out.emplace_back(pal[v], occ[v]);
        sort(out.begin(), out.end());
        for (auto& [p, c] : out) printf("%s:%lld ", p.c_str(), c);
        printf("\n");
    }
}
