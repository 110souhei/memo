// 使い方: gen <seed> [big]
// 出力: T
// それぞれのテストケースの前に空行を入れる
// テストケースは次の形式
//   Q                      (クエリ数)
//   Q 行の操作
//   操作は以下のいずれか
//     1 x y                (点 (x,y) を凸包に追加)
//     2 x y                (点 (x,y) が現在の凸包内にあるかを調べる)
//     3                    (現在の凸包の頂点数を調べる)
// すべての座標は整数 (big モードでは 0..1e9、通常は 0..10)
// big モードでは T=1、Q=200000
//
// 答え: 各行に答えを出力
//   - 2 の操作の答えは 0 (外側), 1 (境界上), 2 (内部) を 1 行ずつ
//   - 3 の操作の答えは凸包の頂点数を 1 行ずつ
// すべての答えは各クエリに対応して順序通りに出力する。

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    bool big = (argc > 2 && string(argv[2]) == "big");

    auto rand_small = [&](ll l, ll r) {
        uniform_int_distribution<ll> d(l, r);
        return d(rng);
    };
    auto rand_big = [&](ll l, ll r) {
        uniform_int_distribution<ll> d(l, r);
        return d(rng);
    };

    if (big) {
        const int Q = 200000;
        cout << 1 << "\n\n";
        cout << Q << "\n";
        // First half: inserts
        for (int i = 0; i < 100000; ++i) {
            ll x = rand_big(0, 1000000000LL);
            ll y = rand_big(0, 1000000000LL);
            cout << "1 " << x << " " << y << "\n";
        }
        // Second half: queries
        for (int i = 0; i < 100000; ++i) {
            if (rng() % 2 == 0) { // contains
                ll x = rand_big(0, 1000000000LL);
                ll y = rand_big(0, 1000000000LL);
                cout << "2 " << x << " " << y << "\n";
            } else { // size
                cout << "3\n";
            }
        }
        return 0;
    }

    int T = 20 + rng() % 31; // 20~50
    cout << T << "\n";
    for (int tc = 0; tc < T; ++tc) {
        cout << "\n"; // empty line before case
        int Q = 1 + rng() % 12; // 1~12 operations
        cout << Q << "\n";

        vector<pair<ll, ll>> inserted;
        vector<string> ops;
        for (int i = 0; i < Q; ++i) {
            int type;
            if (inserted.empty()) {
                type = (rng() % 2 == 0) ? 1 : 2; // insert or contain
            } else {
                type = rng() % 3; // 0 insert, 1 contain, 2 size
            }
            if (type == 0) { // insert
                ll x, y;
                if (!inserted.empty() && rng() % 5 == 0) { // 20% chance duplicate
                    int idx = rng() % inserted.size();
                    x = inserted[idx].first;
                    y = inserted[idx].second;
                } else {
                    x = rand_small(0, 10);
                    y = rand_small(0, 10);
                }
                inserted.emplace_back(x, y);
                ops.push_back("1 " + to_string(x) + " " + to_string(y));
            } else if (type == 1) { // contains
                ll x = rand_small(0, 10);
                ll y = rand_small(0, 10);
                ops.push_back("2 " + to_string(x) + " " + to_string(y));
            } else { // size
                ops.push_back("3");
            }
        }
        for (auto &s : ops) cout << s << "\n";
    }
    return 0;
}
