// 使い方: gen <seed> [big]
// 出力: T
//   T 行目ごとに、空行のあとに 1 行で L R
//   ここで L は区間の下限（0 ≤ L ≤ 10^12）、R は上限（L < R ≤ 10^12, R-L ≤ 10^7）で、
//   R は上限を除く（[L, R)）範囲で素数を列挙する。
// 答え: 各テストケースごとに 1 行に区間 [L, R) に含まれるすべての素数（昇順）を空白で区切って出力する。
//   例: L=10, R=20 なら "11 13 17 19" が 1 行で出力される。
//   もし範囲に素数が無ければ空行を出力する。
#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    if (argc < 2) return 0;
    mt19937_64 rng(atoll(argv[1]));
    bool big = argc > 2 && string(argv[2]) == "big";

    vector<pair<long long,long long>> cases;
    const long long MAXR = 1000000000000LL;      // 10^12
    const long long MAXLEN = 10000000LL;        // 10^7

    auto add_case = [&](long long L, long long R){
        if (L < 0) L = 0;
        if (R > MAXR) R = MAXR;
        if (L > R) swap(L, R);
        if (R - L > MAXLEN) R = L + MAXLEN;
        cases.emplace_back(L, R);
    };

    if (big) {
        long long L = MAXR - MAXLEN + (rng() % (MAXLEN + 1));
        long long len = 1 + (rng() % (int)MAXLEN);
        long long R = L + len;
        add_case(L, R);
        cout << 1 << "\n\n";
        cout << L << " " << R << "\n";
        return 0;
    }

    // Edge cases
    add_case(0, 0);
    add_case(0, 1);
    add_case(0, 2);
    add_case(1, 1);
    add_case(1, 2);
    add_case(2, 2);
    add_case(MAXR - 10, MAXR - 5);
    add_case(MAXR - 1, MAXR);

    // Random small cases
    int T_desired = 20 + rng() % 31; // 20..50
    while ((int)cases.size() < T_desired) {
        int type = rng() % 3;
        if (type == 0) { // tiny
            long long L = rng() % 20;
            long long R = L + (rng() % 5);
            add_case(L, R);
        } else if (type == 1) { // medium small but non‑trivial
            long long L = rng() % 1000;
            long long len = 1 + rng() % 10;
            add_case(L, L + len);
        } else { // large close to 10^12
            long long len = 1 + rng() % 1000000; // up to 1e6
            long long L = MAXR - MAXLEN + (rng() % (MAXLEN - len + 1));
            add_case(L, L + len);
        }
    }

    cout << cases.size() << "\n";
    for (auto [L, R] : cases) {
        cout << "\n" << L << " " << R << "\n";
    }
    return 0;
}
