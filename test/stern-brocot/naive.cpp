// 木を 1 段ずつ降りる。近似と二分探索は、分子・分母が n 以下の分数を全部調べる
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef __int128 lll;
typedef pair<ll, ll> Frac;

struct Node {
    Frac lo{0, 1}, hi{1, 0};
    Frac val() { return {lo.first + hi.first, lo.second + hi.second}; }
    void go(char c) { (c == 'L' ? hi : lo) = val(); }
};

bool less_than(Frac a, Frac b) { return (lll)a.first * b.second < (lll)b.first * a.second; }

// 根から f までの頂点と、通った向き
pair<vector<Node>, string> walk(Frac f) {
    vector<Node> v(1);
    string s;
    while (v.back().val() != f) {
        Node x = v.back();
        s += less_than(f, x.val()) ? 'L' : 'R';
        x.go(s.back());
        v.push_back(x);
    }
    return {v, s};
}

void out(Frac f) { printf(" %lld/%lld", f.first, f.second); }

int main() {
    int T;
    scanf("%d", &T);
    while (T--) {
        int t;
        scanf("%d", &t);
        if (t == 1) {
            ll a, b, c, d, k;
            scanf("%lld %lld %lld %lld %lld", &a, &b, &c, &d, &k);
            auto [u, s] = walk({a, b});
            auto [v, s2] = walk({c, d});
            vector<pair<char, int>> runs;
            for (char ch : s) {
                if (runs.empty() || runs.back().first != ch) runs.push_back({ch, 0});
                runs.back().second++;
            }
            printf("%d", (int)runs.size());
            for (auto [ch, n] : runs) printf(" %c %d", ch, n);
            out({a, b});
            Frac m;
            for (size_t i = 0; i < min(u.size(), v.size()); i++) if (u[i].val() == v[i].val()) m = u[i].val();
            out(m);
            out(k < (ll)u.size() ? u[k].val() : Frac(-1, -1));
            out(u.back().lo), out(u.back().hi);
            puts("");
        } else if (t == 2) {
            int m;
            scanf("%d", &m);
            Node x;
            while (m--) {
                char c;
                int n;
                scanf(" %c %d", &c, &n);
                while (n--) x.go(c);
            }
            out(x.val());
            puts("");
        } else if (t == 3 || t == 4) {
            ll n, x, y;
            int type = -1;
            scanf("%lld %lld %lld", &n, &x, &y);
            if (t == 4) scanf("%d", &type);
            Frac lo(0, 1), hi(1, 0);
            if (t == 3 && x == 0) hi = lo;
            for (ll p = 1; p <= n; p++) for (ll q = 1; q <= n; q++) {
                if (gcd(p, q) != 1) continue;
                Frac f(p, q);
                lll l = (lll)p * y, r = (lll)x * q;
                bool small, large;   // 下側の候補か、上側の候補か
                if (type == -1) small = l <= r, large = l >= r;
                else {
                    if (type == 0) small = l <= r;
                    else if (type == 1) small = l < r;
                    else if (type == 2) small = l * p <= r * q;
                    else small = type == 3;
                    large = !small;
                }
                if (small && less_than(lo, f)) lo = f;
                if (large && less_than(f, hi)) hi = f;
            }
            out(lo), out(hi);
            puts("");
        } else {
            for (int i = 0; i < 6; i++) scanf("%*lld");
            puts("ok");
        }
    }
}
