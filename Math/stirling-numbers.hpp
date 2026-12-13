// 第一種・第二種 Stirling 数および Bell 数（0 〜 n）を mod 998244353 で計算
// ベル数は S の和で求める。

// unsigned Stirling numbers of the first kind (c(i, k))
vector<vector<ll>> stirling1(int n) {
    vector<vector<ll>> c(n + 1);
    c[0] = {1};
    for (int i = 0; i < n; ++i) {                     // 0 ≤ i < n  → row i+1
        c[i + 1].assign(i + 2, 0);                    // k : 0 … i+1
        for (int k = 0; k <= i + 1; ++k) {
            ll val = 0;
            if (k > 0) val = (val + c[i][k - 1]) % mod;          // c(i, k-1)
            if (k <= i) {
                val = (val + (ll)i * c[i][k]) % mod;              // i * c(i, k)
            }
            c[i + 1][k] = val;
        }
    }
    return c;
}

// Stirling numbers of the second kind (S(i, k))
vector<vector<ll>> stirling2(int n) {
    vector<vector<ll>> s(n + 1);
    s[0] = {1};
    for (int i = 0; i < n; ++i) {                     // 0 ≤ i < n  → row i+1
        s[i + 1].assign(i + 2, 0);                    // k : 0 … i+1
        for (int k = 0; k <= i + 1; ++k) {
            ll val = 0;
            if (k > 0) val = (val + s[i][k - 1]) % mod;          // S(i, k-1)
            if (k <= i) {
                val = (val + (ll)k * s[i][k]) % mod;              // k * S(i, k)
            }
            s[i + 1][k] = val;
        }
    }
    return s;
}

// Bell numbers B(0 … n) = sum_k S(n, k)
vector<ll> bell(int n) {
    auto S = stirling2(n);
    vector<ll> B(n + 1, 0);
    B[0] = 1; // S[0][0]
    for (int i = 1; i <= n; ++i) {
        ll sum = 0;
        for (int k = 0; k <= i; ++k) {
            sum += S[i][k];
            if (sum >= mod) sum -= mod;   // partial mod to keep number small
        }
        B[i] = sum % mod;
    }
    return B;
}
