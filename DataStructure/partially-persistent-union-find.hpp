// 部分永続 Union-Find。unite のたびに時刻が 1 進み、過去の時刻の状態を問い合わせられる
// 経路圧縮なし、サイズで併合するので、親をたどる回数は O(log N)
struct PartiallyPersistentUnionFind {
    vector<int> par, tm;   // tm[x]: x が根でなくなった時刻 (根なら INT_MAX)
    vector<vector<pair<int, int>>> sz;   // 根 x のサイズの履歴 {時刻, サイズ}
    int now = 0;   // これまでの unite の回数

    explicit PartiallyPersistentUnionFind(int n) : par(n), tm(n, INT_MAX), sz(n, {{0, 1}}) {
        iota(par.begin(), par.end(), 0);
    }

    // 時刻を 1 進めて併合する。併合したら true (同じ成分でも時刻は進む)
    bool unite(int a, int b) {
        now++;
        a = leader(now, a), b = leader(now, b);
        if (a == b) return false;
        if (sz[a].back().second < sz[b].back().second) swap(a, b);
        par[b] = a, tm[b] = now;
        sz[a].emplace_back(now, sz[a].back().second + sz[b].back().second);
        return true;
    }

    // 時刻 t (unite を t 回した直後) の状態。t > now は now と同じ
    int leader(int t, int x) const {
        t = min(t, now);
        while (tm[x] <= t) x = par[x];
        return x;
    }
    bool same(int t, int a, int b) const { return leader(t, a) == leader(t, b); }
    int size(int t, int x) const {
        t = min(t, now);
        x = leader(t, x);
        auto it = partition_point(sz[x].begin(), sz[x].end(), [&](const pair<int, int>& p) { return p.first <= t; });
        return prev(it)->second;
    }

    // a と b が初めて同じ成分になった時刻。a == b なら 0、今もつながっていなければ -1
    int connected_time(int a, int b) const {
        // 根へ向かう辺の時刻は増えていくので、時刻の小さいほうを 1 つずつ上げる
        while (a != b) {
            if (tm[a] > tm[b]) swap(a, b);
            if (tm[a] == INT_MAX) return -1;
            int t = tm[a];
            a = par[a];
            if (a == b) return t;
        }
        return 0;
    }
};
