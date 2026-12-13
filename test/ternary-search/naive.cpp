/*
 * 直感的な暴力解。  
 * 整数領域では [lo,hi] まで全探索。  
 * 実数領域では、凸二次と |x-d| の構成から最小値は
 *  lo, hi, d,  c±b/(2a) のいずれかに達する。  
 * それらを範囲内に落とし込み、関数値を計算して最小を探す。
 */

#include <bits/stdc++.h>
using namespace std;

// 整数版の関数値
inline long long f_int(long long a, long long b, long long c, long long d, long long e, long long x) {
    return a * (x - c) * (x - c) + b * llabs(x - d) + e;
}

// 実数版の関数値
inline double f_double(long long a, long long b, long long c, long long d, long long e, double x) {
    return a * (x - c) * (x - c) + b * fabs(x - d) + e;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    if (!(cin >> T)) return 0;
    for (int tc = 0; tc < T; ++tc) {
        int type;
        long long a, b, c, d, e;
        cin >> type >> a >> b >> c >> d >> e;
        if (type == 1) {
            long long lo, hi;
            cin >> lo >> hi;
            long long best_x = lo;
            long long best_val = f_int(a, b, c, d, e, lo);
            for (long long x = lo + 1; x <= hi; ++x) {
                long long val = f_int(a, b, c, d, e, x);
                if (val < best_val || (val == best_val && x < best_x)) {
                    best_val = val;
                    best_x = x;
                }
            }
            cout << best_x << '\n';
        } else { // type == 2
            double lo, hi;
            cin >> lo >> hi;
            vector<double> cand;
            cand.push_back(lo);
            cand.push_back(hi);
            // d is a kink
            if (lo <= d && d <= hi) cand.push_back(d);

            // side minima of quadratic
            if (a > 0) {
                double v1 = c - double(b) / (2.0 * a);  // for x >= d
                double v2 = c + double(b) / (2.0 * a);  // for x < d
                if (lo <= v1 && v1 <= hi) cand.push_back(v1);
                if (lo <= v2 && v2 <= hi) cand.push_back(v2);
            }

            double best_val = numeric_limits<double>::infinity();
            for (double x : cand) {
                double val = f_double(a, b, c, d, e, x);
                if (val < best_val) best_val = val;
            }
            cout.setf(ios::fixed);
            cout << setprecision(15) << best_val << '\n';
        }
    }
    return 0;
}
