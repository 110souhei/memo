#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../Math/lu-decomposition.hpp"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        int n;
        cin >> n;
        vector<vector<double>> a(n, vector<double>(n));
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                long long val;
                cin >> val;
                a[i][j] = double(val);
            }
        }
        vector<double> b(n);
        for (int i = 0; i < n; i++) {
            long long val;
            cin >> val;
            b[i] = double(val);
        }

        LU dec(a);
        int det_sign = dec.det_sign();
        double log_abs_det = dec.log_abs_det();
        if (fabs(log_abs_det) < 0.5e-9) log_abs_det = 0.0;
        vector<double> x = dec.solve(b);
        vector<vector<double>> inv = dec.inverse();

        printf("%d %.9f\n", det_sign, log_abs_det);
        for (int i = 0; i < n; i++) {
            if (i) printf(" ");
            double v = x[i];
            if (fabs(v) < 0.5e-9) v = 0.0;
            printf("%.9f", v);
        }
        printf("\n");
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                if (j) printf(" ");
                double v = inv[i][j];
                if (fabs(v) < 0.5e-9) v = 0.0;
                printf("%.9f", v);
            }
            printf("\n");
        }
    }
    return 0;
}
