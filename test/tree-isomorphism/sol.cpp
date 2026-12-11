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
#include "../../Graph/tree-isomorphism.hpp"

// 番号を最初に現れた順に振り直す (同型類の分け方だけを比べる)
vector<int> normalize(const vector<int>& a) {
    map<int, int> mp;
    vector<int> res;
    for (int x : a) {
        if (!mp.count(x)) {
            int s = mp.size();
            mp[x] = s;
        }
        res.push_back(mp[x]);
    }
    return res;
}

void print(const vector<int>& a) {
    rep(i, (int)a.size()) printf("%d%c", a[i], i + 1 == (int)a.size() ? '\n' : ' ');
    if (a.empty()) puts("");
}

// 出力 (各ケース):
// 1. K 本の木を 1 つの構造体で根付きで分類した後の種類数
// 2. 全頂点 (木の順に並べる) の同型類の分け方
// 3. 木ごとに新しい構造体で分類したときの種類数
// 4. 木ごとの中心
// 5. 根なし木としての分け方
// 6. 木の組 (i < j) ごとの根付きの同型 / 根なしの同型
int main() {
    int T;
    cin >> T;
    while (T--) {
        int K;
        cin >> K;
        vector<Graph<int>> gs;
        vector<int> roots;
        rep(k, K) {
            int n, r;
            cin >> n >> r;
            Graph<int> g(n);
            rep(i, n - 1) {
                int u, v;
                cin >> u >> v;
                g.add_edge(u, v);
            }
            gs.push_back(g), roots.push_back(r);
        }

        TreeIsomorphism ti;
        vector<int> all;
        int kinds = 0;
        rep(k, K) {
            auto [ids, c] = ti.classify(gs[k], roots[k]);
            if (c < kinds) puts("BAD kinds decrease");
            kinds = c;
            for (int x : ids) {
                if (x < 0 || x >= c) puts("BAD range");
                all.push_back(x);
            }
        }
        printf("%d\n", kinds);
        print(normalize(all));

        vector<int> fresh;
        rep(k, K) {
            TreeIsomorphism t2;
            auto [ids, c] = t2.classify(gs[k], roots[k]);
            if ((int)set<int>(ids.begin(), ids.end()).size() != c) puts("BAD fresh kinds");
            fresh.push_back(c);
        }
        print(fresh);

        rep(k, K) {
            auto c = TreeIsomorphism::centers(gs[k]);
            sort(c.begin(), c.end());
            for (int x : c) printf("%d,", x);
            printf("%c", k + 1 == K ? '\n' : ' ');
        }

        TreeIsomorphism tu;
        vector<int> un;
        rep(k, K) un.push_back(tu.unrooted_id(gs[k]));
        print(normalize(un));

        string s1, s2;
        rep(i, K) for (int j = i + 1; j < K; j++) {
            s1 += '0' + rooted_tree_isomorphic(gs[i], roots[i], gs[j], roots[j]);
            s2 += '0' + tree_isomorphic(gs[i], gs[j]);
        }
        printf("%s / %s\n", s1.c_str(), s2.c_str());
    }
}
