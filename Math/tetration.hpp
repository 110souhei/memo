struct PowerTower {
    static constexpr int LIM = 64;   // 64 以上なら、どの m でも指数を φ(m) で割った余りに落とせる
    vector<ll> ms;   // m, φ(m), φ(φ(m)), ..., 1

    PowerTower(ll m) : ms{m} {
        while (ms.back() > 1) {
            ll x = ms.back(), phi = x;
            for (ll p = 2; p <= x / p; p += 1 + (p & 1)) {
                if (x % p) continue;
                phi -= phi / p;
                while (x % p == 0) x /= p;
            }
            if (x > 1) phi -= phi / x;
            ms.push_back(phi);
        }
    }

    // a[0]^(a[1]^(a[2]^...)) mod m
    ll tower(const vector<ll>& a) const {
        int n = a.size(), k = min(n, (int)ms.size() - 1);
        vector<int> real(n + 1, 1);   // real[i]: a[i] から上の塔の実際の値 (LIM で打ち切る)
        for (int i = n - 1; i >= 0; i--) {
            if (a[i] <= 1) {
                real[i] = real[i + 1] == 0 ? 1 : a[i];
                continue;
            }
            for (int j = 0; j < real[i + 1] && real[i] < LIM; j++) real[i] = min<ll>(LIM, real[i] * min<ll>(LIM, a[i]));
        }
        ll r = 1 % ms[k];
        for (int i = k - 1; i >= 0; i--) {
            unsigned long long e = real[i + 1];
            if (real[i + 1] >= LIM) e = (unsigned long long)r + ms[i + 1];
            r = pow_mod(a[i], e, ms[i]);
        }
        return r;
    }

    // a^(a^(a^...)) (a が b 個) mod m
    ll tetration(ll a, ll b) const {
        if (a == 0) return (b % 2 == 0) % ms[0];
        return tower(vector<ll>(min(b, 100LL), a));   // 100 段より上は余りに影響しない
    }

private:
    static ll pow_mod(ll a, unsigned long long e, ll m) {
        ll r = 1 % m;
        for (a %= m; e; e >>= 1) {
            if (e & 1) r = (__int128)r * a % m;
            a = (__int128)a * a % m;
        }
        return r;
    }
};
