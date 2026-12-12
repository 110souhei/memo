// Stern-Brocot 木。分数は (分子, 分母)。0/1 と 1/0 は両端の番兵
struct SternBrocot {
    using Frac = pair<ll, ll>;
    using Path = vector<pair<char, ll>>;   // ('L' か 'R', 続けて進む回数)

    // 根 1/1 から f までの道
    static Path encode(Frac f) {
        auto [p, q] = f;
        Path path;
        while (p != q) {
            if (p > q) {
                ll k = (p - 1) / q;
                path.push_back({'R', k});
                p -= k * q;
            } else {
                ll k = (q - 1) / p;
                path.push_back({'L', k});
                q -= k * p;
            }
        }
        return path;
    }

    // 道の先の頂点の部分木が表す開区間 (lo, hi)
    static pair<Frac, Frac> interval(const Path& path) {
        Frac lo(0, 1), hi(1, 0);
        for (auto [c, k] : path) {
            if (c == 'R') advance(lo, hi, k);
            else advance(hi, lo, k);
        }
        return {lo, hi};
    }

    static pair<Frac, Frac> range(Frac f) { return interval(encode(f)); }

    // 道の先の分数
    static Frac decode(const Path& path) {
        auto [lo, hi] = interval(path);
        return {lo.first + hi.first, lo.second + hi.second};
    }

    static Frac lca(Frac a, Frac b) {
        Path x = encode(a), y = encode(b), z;
        for (size_t i = 0; i < x.size() && i < y.size(); i++) {
            if (x[i].first != y[i].first) break;
            z.push_back({x[i].first, min(x[i].second, y[i].second)});
            if (x[i].second != y[i].second) break;
        }
        return decode(z);
    }

    // 深さ d の祖先 (根が 0、自分も含む)。f が d より浅ければ (-1, -1)
    static Frac ancestor(Frac f, ll d) {
        Path path;
        for (auto [c, k] : encode(f)) {
            if (d == 0) break;
            path.push_back({c, min(k, d)});
            d -= min(k, d);
        }
        if (d > 0) return {-1, -1};
        return decode(path);
    }

    // ok(p, q) は小さい分数で true、大きい分数で false になる単調な判定。
    // 分子・分母が n 以下で {true の最大, false の最小} を返す。判定は O(log n) 回
    template <class F>
    static pair<Frac, Frac> search(ll n, F ok) {
        Frac lo(0, 1), hi(1, 0);
        if (n < 1) return {lo, hi};
        // 各周の最初の中間の分数は、動かす側 u に入ることが分かっている
        for (bool right = ok(1LL, 1LL);; right = !right) {
            Frac &u = right ? lo : hi, &v = right ? hi : lo;
            ll lim = reach(u, v, n);
            if (lim == 0) return {lo, hi};
            auto check = [&](ll k) {
                return (bool)ok(u.first + k * v.first, u.second + k * v.second) == right;
            };
            ll l = 1, r = lim + 1;
            for (ll w = 1; l + w < r;) {
                if (check(l + w)) l += w, w *= 2;
                else r = l + w;
            }
            while (r - l > 1) {
                ll m = (l + r) / 2;
                (check(m) ? l : r) = m;
            }
            advance(u, v, l);
        }
    }

    // 分子・分母が n 以下で {x/y 以下の最大, x/y 以上の最小}。x >= 0, y >= 1 (約分は不要)
    static pair<Frac, Frac> approximate(ll n, ll x, ll y) {
        Frac lo(0, 1), hi(1, 0);
        // s = x * lo.q - y * lo.p、t = y * hi.p - x * hi.q を互除法で減らしていく
        ll s = x, t = y;
        for (bool right = true;; right = !right) {
            Frac &u = right ? lo : hi, &v = right ? hi : lo;
            ll &a = right ? s : t, &b = right ? t : s;
            ll lim = reach(u, v, n);
            if (lim == 0) return {lo, hi};
            ll k = min(a / b, lim);
            advance(u, v, k);
            a -= k * b;
            if (a == 0) return {u, u};
        }
    }

private:
    // u を v の向きに k 回動かす
    static void advance(Frac& u, const Frac& v, ll k) {
        u.first += k * v.first;
        u.second += k * v.second;
    }

    // u + k v の分子・分母がどちらも n 以下になる最大の k
    static ll reach(const Frac& u, const Frac& v, ll n) {
        ll k = numeric_limits<ll>::max();
        if (v.first) k = min(k, (n - u.first) / v.first);
        if (v.second) k = min(k, (n - u.second) / v.second);
        return k;
    }
};
