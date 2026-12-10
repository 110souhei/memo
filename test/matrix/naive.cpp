// 素朴に三重ループで計算する。累乗は e 回掛ける
#include <bits/stdc++.h>
using namespace std;
using u64 = unsigned long long;
using M = vector<vector<u64>>;

M read(int h, int w) {
    M a(h, vector<u64>(w));
    for (auto& r : a) for (auto& x : r) cin >> x;
    return a;
}

M mul(const M& a, const M& b) {
    int h = a.size(), m = b.size(), w = b[0].size();
    M c(h, vector<u64>(w, 0));
    for (int i = 0; i < h; i++)
        for (int j = 0; j < w; j++)
            for (int k = 0; k < m; k++) c[i][j] += a[i][k] * b[k][j];
    return c;
}

void print(const M& a) {
    for (auto& r : a) {
        for (u64 x : r) printf("%llu ", x);
        printf("\n");
    }
}

int main() {
    int t;
    cin >> t;
    while (t--) {
        int h, m, w, e;
        cin >> h >> m >> w >> e;
        M A = read(h, m), B = read(m, w), C = read(h, m), D = read(m, m);
        vector<u64> v(m);
        for (auto& x : v) cin >> x;
        print(mul(A, B));
        M S = A, T = A;
        for (int i = 0; i < h; i++) for (int j = 0; j < m; j++) S[i][j] += C[i][j], T[i][j] -= C[i][j];
        print(S);
        print(T);
        M P(m, vector<u64>(m, 0));
        for (int i = 0; i < m; i++) P[i][i] = 1;
        for (int i = 0; i < e; i++) P = mul(P, D);
        print(P);
        for (int i = 0; i < h; i++) {
            u64 s = 0;
            for (int k = 0; k < m; k++) s += A[i][k] * v[k];
            printf("%llu ", s);
        }
        printf("\n");
    }
}
