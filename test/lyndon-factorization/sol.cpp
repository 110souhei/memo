#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../String/lyndon-factorization.hpp"

void print(const vector<int>& a) {
    printf("%d:", (int)a.size());
    for (int x : a) printf(" %d", x);
    puts("");
}

// 出力: Lyndon 分解の区切り / 最小の巡回シフトの開始位置 / 各接頭辞の最小の接尾辞の開始位置
//       / 長さ n 以下の Lyndon 語 (1 行に 1 語) と個数 / de Bruijn 列の長さと (短いとき) 中身
// string と vector で結果が同じか、de Bruijn 列の性質は中で確かめ、だめなら BAD を出す
int main() {
    int T;
    cin >> T;
    while (T--) {
        int N;
        cin >> N;
        vector<int> a(N);
        string s(N, 'a');
        vector<ll> b(N);
        rep(i, N) {
            cin >> a[i];
            s[i] = 'a' + a[i];
            b[i] = (a[i] - 10) * 1000000000000LL;
        }
        auto cut = lyndon_factorization(s);
        if (cut != lyndon_factorization(a) || cut != lyndon_factorization(b)) puts("BAD factorization type");
        print(cut);
        int sh = min_cyclic_shift(s);
        if (sh != min_cyclic_shift(a) || sh != min_cyclic_shift(b)) puts("BAD shift type");
        printf("%d\n", sh);
        auto suf = min_suffix_of_prefixes(s);
        if (suf != min_suffix_of_prefixes(a) || suf != min_suffix_of_prefixes(b)) puts("BAD suffix type");
        print(suf);

        int k, n;
        cin >> k >> n;
        int cnt = 0;
        enumerate_lyndon_words(k, n, [&](const vector<int>& w) {
            cnt++;
            print(w);
        });
        printf("%d\n", cnt);
        auto d = de_bruijn_sequence(k, n);
        int L = k > 0 && n > 0 ? 1 : 0;
        rep(i, n) L *= k;
        if ((int)d.size() != L) puts("BAD de Bruijn length");
        vector<int> seen(L);
        rep(i, (int)d.size()) {
            int v = 0;
            rep(j, n) {
                int c = d[(i + j) % d.size()];
                if (c < 0 || c >= k) puts("BAD de Bruijn char"), c = 0;
                v = v * k + c;
            }
            if (seen[v]++) puts("BAD de Bruijn twice");
        }
        printf("%d\n", (int)d.size());
        if (L <= 32) print(d);
    }
}
