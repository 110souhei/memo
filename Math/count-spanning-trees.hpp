// 無向多重グラフの全域木の個数 (mod 998244353)。行列木定理: ラプラシアンから 1 行 1 列を除いた行列の行列式。O(N^3 + M)
long long count_spanning_trees(int n, const vector<pair<int, int>>& edges) {
    if (n == 1) return 1;
    const int m = n - 1;   // 頂点 n - 1 の行と列を除く
    vector<vector<long long>> a(m, vector<long long>(m, 0));
    for (auto [u, v] : edges) {
        if (u == v) continue;   // 自己ループは全域木に使えない
        if (u < m) a[u][u]++;
        if (v < m) a[v][v]++;
        if (u < m && v < m) a[u][v]--, a[v][u]--;
    }
    for (auto& row : a)
        for (auto& x : row) x = (x % mod + mod) % mod;
    auto pw = [](long long b, long long e) {
        long long r = 1;
        for (b %= mod; e; e >>= 1, b = b * b % mod)
            if (e & 1) r = r * b % mod;
        return r;
    };
    long long det = 1;
    for (int c = 0; c < m; c++) {
        int p = c;
        while (p < m && a[p][c] == 0) p++;
        if (p == m) return 0;   // 非連結
        if (p != c) {
            swap(a[p], a[c]);
            det = (mod - det) % mod;   // 行の入れ替えで符号が変わる
        }
        det = det * a[c][c] % mod;
        long long inv = pw(a[c][c], mod - 2);
        for (int r = c + 1; r < m; r++) {
            if (a[r][c] == 0) continue;
            long long t = a[r][c] * inv % mod;
            for (int k = c; k < m; k++) a[r][k] = (a[r][k] + (mod - t) * a[c][k]) % mod;
        }
    }
    return det;
}
