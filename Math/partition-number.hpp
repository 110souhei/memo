// パーティション数をEuler五角数定理で計算する

vector<ll> partition_numbers(int n) {
    vector<ll> p(n + 1);
    p[0] = 1;
    if (n == 0) return p;

    // 事前に五角数と符号を生成
    vector<int> pent;
    vector<int> sign;          // +1 or -1
    for (int i = 1;; ++i) {
        int g1 = i * (3 * i - 1) / 2;
        if (g1 > n) break;
        pent.push_back(g1);
        sign.push_back((i & 1) ? 1 : -1);
        int g2 = i * (3 * i + 1) / 2;
        if (g2 <= n) {
            pent.push_back(g2);
            sign.push_back((i & 1) ? 1 : -1);
        }
    }

    int m = pent.size();
    for (int k = 1; k <= n; ++k) {
        long long sum = 0;
        for (int idx = 0; idx < m && pent[idx] <= k; ++idx) {
            sum += sign[idx] * p[k - pent[idx]];
        }
        sum %= mod;
        if (sum < 0) sum += mod;
        p[k] = sum;
    }
    return p;
}
