#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../String/lcs.hpp"

// s が t の部分列か
template <typename S>
bool is_subseq(const S& s, const S& t) {
    size_t j = 0;
    for (auto& x : t) if (j < s.size() && s[j] == x) j++;
    return j == s.size();
}

// 「LCS の長さ 編集距離」を出す。復元した列、Myers 版、string 版、vector<ll> 版はその場で確かめる
template <typename S>
void check(const S& a, const S& b, int L, int e, const char* name) {
    if (lcs_length(a, b) != L) printf("BAD lcs_length %s\n", name);
    S c = lcs(a, b);
    if ((int)c.size() != L || !is_subseq(c, a) || !is_subseq(c, b)) printf("BAD lcs %s\n", name);
    if (edit_distance(a, b) != e) printf("BAD edit_distance %s\n", name);
    if (edit_distance_myers(a, b) != e) printf("BAD edit_distance_myers %s\n", name);
}

int main() {
    int T;
    scanf("%d", &T);
    while (T--) {
        int n, m;
        scanf("%d %d", &n, &m);
        vector<int> a(n), b(m);
        for (auto& x : a) scanf("%d", &x);
        for (auto& x : b) scanf("%d", &x);
        int L = lcs_length(a, b), e = edit_distance(a, b);
        check(a, b, L, e, "int");
        vector<ll> la, lb;
        for (int x : a) la.push_back(x * 1000000007LL + 3);
        for (int x : b) lb.push_back(x * 1000000007LL + 3);
        check(la, lb, L, e, "ll");
        if (all_of(a.begin(), a.end(), [](int x) { return x < 26; }) && all_of(b.begin(), b.end(), [](int x) { return x < 26; })) {
            string sa, sb;
            for (int x : a) sa += char('a' + x);
            for (int x : b) sb += char('a' + x);
            check(sa, sb, L, e, "string");
        }
        printf("%d %d\n", L, e);
    }
}
