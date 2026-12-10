// a x + b y = gcd(a, b) となる (x, y) を 1 組求め、gcd(a, b) を返す (a, b >= 0)
ll ext_gcd(ll a, ll b, ll& x, ll& y) {
    if (b == 0) {
        x = 1, y = 0;
        return a;
    }
    ll d = ext_gcd(b, a % b, y, x);
    y -= a / b * x;
    return d;
}

// x ≡ r[i] (mod m[i]) をすべて満たす x を求める。
// 解は x ≡ y (mod z) の形になるので {y, z} を返す (0 <= y < z, z は m の最小公倍数)。解がなければ {0, -1}
pair<ll, ll> crt(const vector<ll>& r, const vector<ll>& m) {
    ll r0 = 0, m0 = 1;
    for (int i = 0; i < (int)r.size(); i++) {
        ll m1 = m[i];
        ll r1 = (r[i] % m1 + m1) % m1;
        if (m0 < m1) {
            swap(r0, r1);
            swap(m0, m1);
        }
        if (m0 % m1 == 0) {
            if (r0 % m1 != r1) return {0, -1};
            continue;
        }
        ll x, y;
        ll g = ext_gcd(m0, m1, x, y);
        if ((r1 - r0) % g != 0) return {0, -1};
        // r0 + m0 t ≡ r1 (mod m1) を t について解く: t ≡ (r1 - r0) / g * x (mod m1 / g)
        ll u = m1 / g;
        __int128 t = (__int128)((r1 - r0) / g % u) * (x % u) % u;
        if (t < 0) t += u;
        r0 += (ll)(m0 * t);
        m0 *= u;
    }
    return {r0, m0};
}
