#include <bits/stdc++.h>
using namespace std;
typedef vector<int> V;

void print(const V& a) {
    printf("%d:", (int)a.size());
    for (int x : a) printf(" %d", x);
    puts("");
}

V rotated(const V& w, int i) {
    V r(w.begin() + i, w.end());
    r.insert(r.end(), w.begin(), w.begin() + i);
    return r;
}

// 定義: 空でなく、自分以外のどの巡回シフトよりも真に小さい
bool is_lyndon(const V& w) {
    for (int i = 1; i < (int)w.size(); i++) {
        if (rotated(w, i) <= w) return false;
    }
    return !w.empty();
}

// 各因子が Lyndon 語で広義単調減少になる区切りを全探索する
void search_cuts(const V& a, V& cut, const V& last, vector<V>& found) {
    int p = cut.back(), n = a.size();
    if (p == n) {
        found.push_back(cut);
        return;
    }
    for (int q = p + 1; q <= n; q++) {
        V w(a.begin() + p, a.begin() + q);
        if (p > 0 && last < w) continue;
        if (!is_lyndon(w)) continue;
        cut.push_back(q);
        search_cuts(a, cut, w, found);
        cut.pop_back();
    }
}

// 長さ n の列が巡回的に 1 回ずつ現れる長さ L の列を、小さい文字から順に試して最初に見つかったもの
bool search_de_bruijn(int k, int n, int L, V& d) {
    set<V> seen;
    int len = d.size(), m = len == L ? L : len - n + 1;
    for (int i = 0; i < m; i++) {
        V w(n);
        for (int j = 0; j < n; j++) w[j] = d[(i + j) % len];
        if (!seen.insert(w).second) return false;
    }
    if (len == L) return true;
    for (int c = 0; c < k; c++) {
        d.push_back(c);
        if (search_de_bruijn(k, n, L, d)) return true;
        d.pop_back();
    }
    return false;
}

int main() {
    int T;
    scanf("%d", &T);
    while (T--) {
        int N;
        scanf("%d", &N);
        V a(N);
        for (auto& x : a) scanf("%d", &x);
        vector<V> found;
        V cut = {0};
        search_cuts(a, cut, {}, found);
        if (found.size() != 1) puts("NAIVE: not unique");
        print(found[0]);

        int best = 0;
        for (int i = 1; i < N; i++) {
            if (rotated(a, i) < rotated(a, best)) best = i;
        }
        printf("%d\n", best);

        V suf(N);
        for (int r = 1; r <= N; r++) {
            int b = 0;
            for (int i = 1; i < r; i++) {
                if (V(a.begin() + i, a.begin() + r) < V(a.begin() + b, a.begin() + r)) b = i;
            }
            suf[r - 1] = b;
        }
        print(suf);

        int k, n;
        scanf("%d %d", &k, &n);
        vector<V> words, cur = {{}};
        for (int len = 1; len <= n; len++) {
            vector<V> nxt;
            for (auto& w : cur) {
                for (int c = 0; c < k; c++) {
                    nxt.push_back(w);
                    nxt.back().push_back(c);
                }
            }
            cur = nxt;
            for (auto& w : cur) if (is_lyndon(w)) words.push_back(w);
        }
        sort(words.begin(), words.end());
        for (auto& w : words) print(w);
        printf("%d\n", (int)words.size());

        int L = k > 0 && n > 0 ? cur.size() : 0;   // k^n
        printf("%d\n", L);
        if (L <= 32) {
            V d;
            if (L > 0) search_de_bruijn(k, n, L, d);
            print(d);
        }
    }
}
