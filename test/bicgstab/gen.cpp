// 使い方: gen <seed> [big]
// 出力: T / ① 〈空行〉 / ② n m (0 ベースの行・列、整数値) / ③ m 行 (r c val) / ④ b ベクトル (n 整数)
//      T は 20〜50(小規模), big 指定時は 1
//      各ケースの前に空行が入る。T の直後も空行が入る。
// 答え: 各ケースについて A*x = b を BiCGSTAB で解いた結果を 9 桁小数点で出力
//      x[i] は printf("%.9f") で出力される。
//      sol.cpp と naive.cpp はこの入力を読み取り、同一形式で答えを出力する。

#include <bits/stdc++.h>
using namespace std;

struct Case {
    int n;
    vector<tuple<int,int,int>> triplet; // r c val
    vector<int> b;
};

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    bool big = argc > 2 && string(argv[2]) == "big";
    vector<Case> allCases;

    if (big) {
        int n = 100000;
        int offPerRow = 4; // 4 off-diagonal + 1 diagonal = 5 per row
        int m = n * (offPerRow + 1); // 5 * 100k = 500k
        Case bigCase;
        bigCase.n = n;
        bigCase.triplet.reserve(m);
        bigCase.b.reserve(n);
        for (int i = 0; i < n; ++i) {
            // choose 4 distinct columns
            vector<int> cols;
            while ((int)cols.size() < offPerRow) {
                int j = rng() % n;
                if (j == i) continue;
                if (find(cols.begin(), cols.end(), j) != cols.end()) continue;
                cols.push_back(j);
            }
            // generate off-diagonal values
            double sumAbs = 0.0;
            for (int c : cols) {
                int val = int(rng() % 11) - 5; // -5 .. 5
                if (val == 0) val = 1; // avoid zero; not necessary but fine
                bigCase.triplet.emplace_back(i, c, val);
                sumAbs += abs(val);
            }
            // diagonal value
            int diag = int(sumAbs) + 1 + int(rng() % 5);
            bigCase.triplet.emplace_back(i, i, diag);
            // b[i]
            int bi = int(rng() % 21) - 10; // -10 .. 10
            bigCase.b.push_back(bi);
        }
        allCases.push_back(move(bigCase));
    } else {
        int T = 30; // fixed T between 20 and 50
        for (int caseIdx = 0; caseIdx < T; ++caseIdx) {
            int n = 1 + rng() % 8; // 1..8
            // decide pattern
            if (caseIdx % 5 == 1 && n >= 2) { // path
                // adjust n
                n = 2 + rng() % 7; // 2..8
            } else if (caseIdx % 5 == 2 && n >= 3) { // star
                n = 3 + rng() % 6; // 3..8
            } else if (caseIdx % 5 == 3 && n >= 2) { // complete
                n = 2 + rng() % 7; // 2..8
            }
            Case cur;
            cur.n = n;
            vector<vector<pair<int,int>>> rowPairs(n);
            // generate based on pattern
            auto addEntry = [&](int r, int c, int val){
                rowPairs[r].emplace_back(c, val);
            };
            if (caseIdx % 5 == 1 && n >= 2) { // path
                for (int i = 0; i < n-1; ++i) {
                    int val1 = int(rng() % 11) - 5;
                    if (val1 == 0) val1 = 1;
                    addEntry(i, i+1, val1);
                    int val2 = int(rng() % 11) - 5;
                    if (val2 == 0) val2 = 1;
                    addEntry(i+1, i, val2);
                }
            } else if (caseIdx % 5 == 2 && n >= 3) { // star
                int center = 0;
                for (int i = 1; i < n; ++i) {
                    int val1 = int(rng() % 11) - 5;
                    if (val1 == 0) val1 = 1;
                    addEntry(center, i, val1);
                    int val2 = int(rng() % 11) - 5;
                    if (val2 == 0) val2 = 1;
                    addEntry(i, center, val2);
                }
            } else if (caseIdx % 5 == 3 && n >= 2) { // complete
                for (int i = 0; i < n; ++i) {
                    for (int j = 0; j < n; ++j) if (i!=j) {
                        int val = int(rng() % 11) - 5;
                        if (val == 0) val = 1;
                        addEntry(i, j, val);
                    }
                }
            } else if (caseIdx % 5 == 4) { // n==1 special
                // no off-diagonals
            } else { // random
                for (int i = 0; i < n; ++i) {
                    for (int j = 0; j < n; ++j) if (i!=j) {
                        if (rng() % 10 < 4) { // ~40% density
                            int val = int(rng() % 11) - 5;
                            if (val == 0) val = 1;
                            addEntry(i, j, val);
                        }
                    }
                }
            }
            // compute diagonal for each row to ensure strict diagonal dominance
            for (int i = 0; i < n; ++i) {
                double sumAbs = 0.0;
                for (auto &p: rowPairs[i]) sumAbs += abs(p.second);
                int diag = int(sumAbs) + 1 + int(rng() % 3);
                addEntry(i, i, diag);
            }
            // duplicate some diagonal entries (to test summed duplicates)
            if (rng() % 3) {
                int r = rng() % n;
                // find diag entry
                for (auto &p: rowPairs[r]) if (p.first == r) {
                    rowPairs[r].push_back(p);
                    break;
                }
            }
            // flatten to triplet vector
            cur.triplet.reserve(2*n + 16); // rough
            for (int i = 0; i < n; ++i) {
                for (auto &p: rowPairs[i]) cur.triplet.emplace_back(i, p.first, p.second);
            }
            // b vector
            cur.b.reserve(n);
            for (int i = 0; i < n; ++i) {
                int bi = int(rng() % 21) - 10; // -10..10
                cur.b.push_back(bi);
            }
            allCases.push_back(move(cur));
        }
    }

    // Output
    cout << allCases.size() << "\n";
    for (const auto& c : allCases) {
        cout << "\n";
        int m = c.triplet.size();
        cout << c.n << " " << m << "\n";
        for (const auto& t : c.triplet) {
            int r, c2, v;
            tie(r, c2, v) = t;
            cout << r << " " << c2 << " " << v << "\n";
        }
        for (int i = 0; i < (int)c.b.size(); ++i) {
            if (i) cout << " ";
            cout << c.b[i];
        }
        cout << "\n";
    }
    return 0;
}
