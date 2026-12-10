// 各頂点 v から nxt[v] へ進む関数グラフのダブリング。max_k 回までの移動を扱う
// w を渡すと、v から進むときの重み w[v] の和も求められる
struct Doubling {
    int n, LOG;
    long long max_k;
    vector<vector<int>> to;            // to[b][v]: v から 2^b 回進んだ先
    vector<vector<long long>> sum;     // sum[b][v]: その間の重みの和

    Doubling(const vector<int>& nxt, long long max_k, const vector<long long>& w = {})
        : n(nxt.size()), LOG(max_k > 0 ? 64 - __builtin_clzll(max_k) : 1), max_k(max_k) {
        to.assign(LOG, nxt);
        if (!w.empty()) sum.assign(LOG, w);
        for (int b = 0; b + 1 < LOG; b++) {
            for (int v = 0; v < n; v++) {
                to[b + 1][v] = to[b][to[b][v]];
                if (!w.empty()) sum[b + 1][v] = sum[b][v] + sum[b][to[b][v]];
            }
        }
    }

    // v から k 回進んだ先 (0 <= k <= max_k)。O(log k)
    int jump(int v, long long k) const {
        for (int b = 0; k; b++, k >>= 1) if (k & 1) v = to[b][v];
        return v;
    }

    // v から k 回進むときの重みの和 {行き先, 和}
    pair<int, long long> jump_sum(int v, long long k) const {
        long long s = 0;
        for (int b = 0; k; b++, k >>= 1) {
            if (k & 1) s += sum[b][v], v = to[b][v];
        }
        return {v, s};
    }

    // ok(v から i 回進んだ先) が i = 0, 1, ..., k で全て true となる最大の k (<= max_k)。
    // ok は途中で false になったらその先も false であること。ok(v) は true であること
    template <typename F>
    long long max_step(int v, F ok) const {
        long long k = 0;
        for (int b = LOG - 1; b >= 0; b--) {
            if (k + (1LL << b) <= max_k && ok(to[b][v])) k += 1LL << b, v = to[b][v];
        }
        return k;
    }
};
