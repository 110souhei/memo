#include <bits/stdc++.h>
#include "../../Math/adaptive-simpson.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int T;
    if (!(std::cin >> T)) return 0;
    for (int tc = 0; tc < T; ++tc) {
        int type;
        std::cin >> type;
        double a, b;
        std::function<double(double)> f;

        if (type == 0) {                       // polynomial
            int deg;
            std::cin >> deg;
            std::vector<double> coeffs(deg + 1);
            for (int i = 0; i <= deg; ++i) std::cin >> coeffs[i];
            std::cin >> a >> b;
            f = [coeffs, deg](double x) {
                double res = coeffs[0];
                for (int i = 1; i <= deg; ++i) res = res * x + coeffs[i];
                return res;
            };
        } else { // sin, cos, exp, rational
            int k;
            std::cin >> k;
            std::cin >> a >> b;
            if (type == 1) f = [k](double x) { return sin(k * x); };
            else if (type == 2) f = [k](double x) { return cos(k * x); };
            else if (type == 3) f = [k](double x) { return exp(k * x); };
            else if (type == 4) f = [k](double x) { return 1.0 / (1.0 + double(k) * x * x); };
        }

        double val1 = integrate(f, a, b);
        double val2 = gauss_legendre(f, a, b, 200);
        printf("%.9f %.9f\n", val1, val2);
    }
    return 0;
}
