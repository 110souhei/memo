// 使い方: gen <seed> [big]
// 出力:
//   T
//   （空行）
//   n m
//   A (m 行 n 列、整数 -5 〜 5)
//   b (m 列)
//   c (n 列)
//   （空行）
//   （上記を T 回繰り返す）
//
// 答え:
//   それぞれのケースについて
//   * 0 の場合（最適解が存在）: 「0 <value>」
//   * 1 の場合（不可決定）: 「1」
//   * 2 の場合（無界）: 「2」
//
//　<value> は最適値（double）を小数点以下6桁で出力する。
//   sol.cpp と naive.cpp はそれを確認し、正しいかをチェックする。

#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    bool big = (argc > 2 && string(argv[2]) == "big");
    if (big) {
        int n = 200, m = 200;
        vector<vector<int>> A(m, vector<int>(n));
        vector<int> b(m), c(n);
        for (int i = 0; i < m; ++i)
            for (int j = 0; j < n; ++j)
                A[i][j] = int(rng() % 2001) - 1000; // [-1000,1000]
        for (int i = 0; i < m; ++i) b[i] = int(rng() % 2001) - 1000;
        for (int j = 0; j < n; ++j) c[j] = int(rng() % 2001) - 1000;
        cout << 1 << '\n' << '\n';
        cout << n << ' ' << m << '\n';
        for (int i = 0; i < m; ++i) {
            for (int j = 0; j < n; ++j) cout << A[i][j] << (j + 1 == n ? '\n' : ' ');
        }
        for (int i = 0; i < m; ++i) cout << b[i] << (i + 1 == m ? '\n' : ' ');
        for (int j = 0; j < n; ++j) cout << c[j] << (j + 1 == n ? '\n' : ' ');
        return 0;
    }

    int T = 40;
    cout << T << '\n';
    for (int tc = 0; tc < T; ++tc) {
        cout << '\n';
        /* sizes between 1 and 4 as in the specification (the brute force enumerates vertices) */
        int n = 1 + rng() % 4;
        int m = 1 + rng() % 4;
        vector<vector<int>> A(m, vector<int>(n));
        vector<int> b(m), c(n);
        for (int i = 0; i < m; ++i)
            for (int j = 0; j < n; ++j)
                A[i][j] = int(rng() % 11) - 5;      // [-5,5]
        for (int i = 0; i < m; ++i) b[i] = int(rng() % 11) - 5;
        for (int j = 0; j < n; ++j) c[j] = int(rng() % 11) - 5;

        /* inject some edge cases */
        int kind = rng() % 10;
        if (kind == 0) { /* infeasible: 0 <= -1 */
            m = 1;
            n = 3;
            A.assign(1, vector<int>(3, 0));
            b[0] = -1;
            c.assign(3, 0);
        } else if (kind == 1) { /* unbounded: x0 free */
            m = 1;
            n = 3;
            A.assign(1, vector<int>(3, 0));
            b[0] = 0; /* 0 <= 0 gives no restriction on x0 */
            c.assign(3, 0);
            c[0] = 1; /* maximize x0 */
        } else if (kind == 2) { /* duplicate constraints */
            if (m >= 2) {
                A[1] = A[0];
                b[1] = b[0];
            }
        } else if (kind == 3) { /* zero row */
            int i = rng() % m;
            fill(A[i].begin(), A[i].end(), 0);
            b[i] = 0;
        } else if (kind == 4) { /* mixed signs in b to trigger surplus vars */
            for (int i = 0; i < m; ++i) b[i] = (rng() % 2 ? -1 : 1);
        } else if (kind == 5) { /* dense random small integers (naive checks feasibility with an absolute 1e-9, so values stay small) */
            for (int i = 0; i < m; ++i)
                for (int j = 0; j < n; ++j)
                    A[i][j] = (int(rng() % 11) - 5);
            for (int i = 0; i < m; ++i) b[i] = (int(rng() % 11) - 5);
            for (int j = 0; j < n; ++j) c[j] = (int(rng() % 11) - 5);
        } else if (kind == 6) { /* ensure all constraints active at optimal */
            for (int i = 0; i < m; ++i)
                for (int j = 0; j < n; ++j)
                    A[i][j] = (i == j ? 1 : 0);
            for (int i = 0; i < m; ++i) b[i] = 1;
            for (int j = 0; j < n; ++j) c[j] = 1;
        }
        /* output the case */
        cout << n << ' ' << m << '\n';
        for (int i = 0; i < m; ++i) {
            for (int j = 0; j < n; ++j)
                cout << A[i][j] << (j + 1 == n ? '\n' : ' ');
        }
        for (int i = 0; i < m; ++i) cout << b[i] << (i + 1 == m ? '\n' : ' ');
        for (int j = 0; j < n; ++j) cout << c[j] << (j + 1 == n ? '\n' : ' ');
    }
    return 0;
}
