#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../String/suffix-automaton.hpp"

// 接頭辞ごとの異なる部分文字列の数 (extend しながら)、出現回数の 2 乗の和、
// クエリごとの contains と出現回数、t との最長共通部分文字列の長さ。
// lcs の位置は中で確かめる。既定のテンプレート引数版と結果が一致するかも見る
int main() {
    int T;
    cin >> T;
    while (T--) {
        string s, t;
        int k;
        cin >> s >> t >> k;
        if (s == "-") s = "";
        if (t == "-") t = "";
        SuffixAutomaton<3> sa;
        for (char ch : s) {
            sa.extend(ch);
            printf("%lld ", sa.count_distinct());
        }
        printf("|\n");
        SuffixAutomaton<> sb(s);
        if (sb.count_distinct() != sa.count_distinct() || sb.size() != sa.size()) puts("BAD default");
        vector<int> occ = sa.occurrences();
        if (occ[0] != (int)s.size()) puts("BAD root");
        ll sq = 0;
        for (int v = 1; v < sa.size(); v++) sq += (ll)occ[v] * occ[v] * (sa.len[v] - sa.len[sa.link[v]]);
        printf("%lld\n", sq);
        for (int i = 0; i < k; i++) {
            string q;
            cin >> q;
            int v = sa.find(q);
            printf("%d %d\n", (int)sa.contains(q), v < 0 ? 0 : occ[v]);
        }
        auto [l, si, ti] = sa.lcs(t);
        if (si < 0 || ti < 0 || si + l > (int)s.size() || ti + l > (int)t.size() || s.substr(si, l) != t.substr(ti, l)) puts("BAD lcs");
        auto [l2, si2, ti2] = sb.lcs(t);
        if (l2 != l) puts("BAD default lcs");
        printf("%d\n", l);
    }
}
