// 使い方: gen <seed> [big]
// 出力: T / (blank line) / n / matrix(n × n)
// 答え: For each case, print the matrix exponential exp(A)
//       with 9 digits after the decimal point.
//       Each row is on a separate line, numbers are space‑separated.
//       A blank line precedes every case (therefore the first case also has one).

#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    bool big = argc >= 3 && string(argv[2]) == "big";

    if (big) {
        // One large test case
        int n = 200;
        printf("1\n\n%d\n", n);
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < n; ++j) {
                double v = -1.0 + double(rng() % 2001) / 1000.0; // [-1,1] with 3 decimal places
                printf("%.3f ", v);
            }
            printf("\n");
        }
        return 0;
    }

    // Random small test cases
    int T = 20 + rng() % 31; // 20..50
    printf("%d\n", T);
    for (int tc = 0; tc < T; ++tc) {
        printf("\n"); // blank line before each case

        int n = 1 + rng() % 8; // sizes 1..8
        printf("%d\n", n);

        // Decide matrix type
        int type = rng() % 6; // 0: random, 1: zeros, 2: identity,
                              // 3: all -1, 4: all 1, 5: negative diag
        vector<vector<double>> A(n, vector<double>(n, 0.0));
        switch (type) {
            case 0:
                for (int i = 0; i < n; ++i)
                    for (int j = 0; j < n; ++j)
                        A[i][j] = -1.0 + double(rng() % 2001) / 1000.0;
                break;
            case 1:
                // all zeros already
                break;
            case 2:
                for (int i = 0; i < n; ++i) A[i][i] = 1.0;
                break;
            case 3:
                for (int i = 0; i < n; ++i)
                    for (int j = 0; j < n; ++j) A[i][j] = -1.0;
                break;
            case 4:
                for (int i = 0; i < n; ++i)
                    for (int j = 0; j < n; ++j) A[i][j] = 1.0;
                break;
            case 5:
                for (int i = 0; i < n; ++i)
                    for (int j = 0; j < n; ++j) A[i][j] = 0.0;
                for (int i = 0; i < n; ++i) A[i][i] = -1.0;
                break;
        }

        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < n; ++j) printf("%.3f ", A[i][j]);
            printf("\n");
        }
    }
    return 0;
}
