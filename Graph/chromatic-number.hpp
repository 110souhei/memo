// 無向グラフ g の彩色数。頂点がなければ 0、自己ループがあれば -1。O(2^N N)
template <typename T>
int chromatic_number(const Graph<T>& g) {
    int n = g.g.size();
    if (n == 0) return 0;
    vector<int> adj(n, 0);
    for (int v = 0; v < n; v++) {
        for (auto& e : g.g[v]) {
            if (e.to == v) return -1;
            adj[v] |= 1 << e.to, adj[e.to] |= 1 << v;
        }
    }
    // ind[S]: S に含まれる独立集合 (空集合を含む) の個数
    vector<int> ind(1 << n);
    ind[0] = 1;
    for (int s = 1; s < (1 << n); s++) {
        int v = __builtin_ctz(s);
        ind[s] = ind[s ^ (1 << v)] + ind[s & ~adj[v] & ~(1 << v)];
    }
    // k 色で塗れる <=> Σ_S (-1)^(n-|S|) ind[S]^k > 0 (包除)。2 つの素数で数え、どちらかで 0 でなければ塗れるとする
    int res = n;
    vector<unsigned long long> pw(1 << n);
    for (unsigned long long p : {1000000007ull, 998244353ull}) {
        fill(pw.begin(), pw.end(), 1);
        for (int k = 1; k < res; k++) {
            unsigned long long sum = 0;
            for (int s = 0; s < (1 << n); s++) {
                pw[s] = pw[s] * ind[s] % p;
                sum += (__builtin_parity(s) != (n & 1)) ? p - pw[s] : pw[s];
            }
            if (sum % p) {
                res = k;
                break;
            }
        }
    }
    return res;
}
