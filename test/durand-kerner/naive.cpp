// test/durand-kerner/naive.cpp
// test/durand-kerner/naive.cpp
// すべての入力を読み取り、Laguerre 法を使って根を求めます。
// 根は長実数倍複素で計算し、元の多項式に対して再精度化後
// 実部・虚部を小数点第6位で出力します。
#include <bits/stdc++.h>
using namespace std;

using ld = long double;
using cd = complex<ld>;

//------------------------------------------------------------
// 評価関数（補助） ---------------------------------------
static cd eval(const vector<cd> &c, const cd &x) {
    if (c.empty()) return 0.0;                 // 0 polynomial
    cd res = c.back();
    for (int i = (int)c.size() - 2; i >= 0; --i) res = res * x + c[i];
    return res;
}

static vector<cd> derivative(const vector<cd> &c) {
    int n = (int)c.size() - 1;
    vector<cd> d(n);
    for (int i = 1; i <= n; ++i) d[i-1] = c[i] * ld(i);
    return d;
}

static vector<cd> secondDerivative(const vector<cd> &c) {
    int n = (int)c.size() - 1;
    vector<cd> d(n-1);
    for (int i = 2; i <= n; ++i) d[i-2] = c[i] * ld(i*(i-1));
    return d;
}

//------------------------------------------------------------
// Laguerre 法（単一根） ------------------------------------
static cd laguerreRoot(const vector<cd> &poly, cd z0, int maxIter = 2000, ld tol = 1e-14) {
    int n = (int)poly.size() - 1;
    cd z = z0;
    for (int it = 0; it < maxIter; ++it) {
        cd p = eval(poly, z);
        if (abs(p) < tol) break;
        vector<cd> d = derivative(poly);
        vector<cd> dd = secondDerivative(poly);
        cd G = eval(d, z) / p;
        cd H = G*G - eval(dd, z) / p;
        cd sqrtTerm = sqrt( (ld)(n-1) * ((ld)n*H - G*G) );
        cd denom1 = G + sqrtTerm;
        cd denom2 = G - sqrtTerm;
        cd denom = (abs(denom1) > abs(denom2)) ? denom1 : denom2;
        cd delta = (ld)n / denom;
        z -= delta;
        if (fabsl(delta.real()) < tol && fabsl(delta.imag()) < tol) break;
    }
    return z;
}

//------------------------------------------------------------
// ポリゴンの除算（合成除算） --------------------------------
static vector<cd> deflate(const vector<cd> &poly, const cd &root) {
    int n = (int)poly.size() - 1;
    vector<cd> q(n);
    q[n-1] = poly[n];
    for (int i = n-2; i >= 0; --i) {
        q[i] = poly[i+1] + q[i+1] * root;
    }
    return q;
}

//------------------------------------------------------------
// 根の洗練（再精度化） -------------------------------------
static cd polishRoot(const vector<cd> &origPoly, cd z) {
    return laguerreRoot(origPoly, z, 2000, 1e-16);
}

//------------------------------------------------------------
// 主処理 ----------------------------------------------------
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int T;
    if (!(cin >> T)) return 0;
    for (int tc = 0; tc < T; ++tc) {
        int d;
        cin >> d;
        vector<double> coeffR(d+1);
        for (int i = 0; i <= d; ++i) cin >> coeffR[i];
        
        // 原始係数を複素長実に変換
        vector<cd> origPoly(d+1);
        for (int i = 0; i <= d; ++i) origPoly[i] = coeffR[i];
        
        vector<cd> curPoly = origPoly;
        vector<cd> roots;
        srand(20231113); // deterministic

        for (int k = 0; k < d; ++k) {
            int n = (int)curPoly.size() - 1;
            // 初期推測：半径1の単位円上の等間隔点
            long double angle = 2.0L * acosl(-1.0L) * (long double)(k+1) / (long double)(n+1);
            cd guess = polar<ld>(1.0L, angle);
            cd r = laguerreRoot(curPoly, guess, 2000, 1e-14);
            r = polishRoot(origPoly, r);  // 再精度化
            roots.push_back(r);
            curPoly = deflate(curPoly, r);
        }
        // ソート：実部昇順、実部差<1e-6なら虚部昇順
        sort(roots.begin(), roots.end(),
             [](const cd &a, const cd &b) {
                 ld ra = a.real(), rb = b.real();
                 if (fabsl(ra - rb) > 1e-6L) return ra < rb;
                 return a.imag() < b.imag();
             });
        
        // 出力
        cout.setf(ios::fixed); cout << setprecision(6);
        for (const cd &x : roots) {
            double re = (double)x.real(), im = (double)x.imag();
            if (fabsl(re) < 5e-7) re = 0.0;
            if (fabsl(im) < 5e-7) im = 0.0;
            cout << re << " " << im << "\n";
        }
    }
    return 0;
}
