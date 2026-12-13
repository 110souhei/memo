// 使い方: gen <seed>
// 出力: テストケース数 T（20〜50）と，各テストケースに対し
//   空行
//   d          : 多項式の次数 (1〜8)
//   c0 c1 … cd : xⁱ の係数 (c_d ≠ 0)
//   （一次係数＝1 から 3 までの整数で乗算した実数係数）
// 答え: sol.cpp と naive.cpp が同じ入力を受け取り，その後
//   d  行を出力する。各行に根の実部と虚部を小数点第 6 位で
//   10 の位まで表示し，|値| < 5e‑7 のときは「0.000000」を表示する。
//   ルートは実部で昇順、実部が 1e‑6 以内で等しい場合は仮想部で
//   昇順に並べ替える。 例: 2 つの実数根 a,b を持つ多項式の場合
//   2
//   a 0
//   b 0
// すべてのケースについて、sol.cpp と naive.cpp の出力が完全に同一
//   になることを確認すること。 これにより Durand–Kerner 法と
//   ラグレール法（複素長実データ型）で計算される数値の収束の正しさ
//   を検証できる。
// 注意: 生成する多項式は度数 1〜8、実根は -5 〜 5 の範囲で
//   同一根から 0.3 以上離れた実数根と、実数部 a、虚数部 b∈[0.3,3] の
//   共役対 (a±bi) を用いた複素根で構成される。先頭係数は 1~3 の
//   整数。必要に応じて極端な値（≈1e9 など）は使用しない。

#include <bits/stdc++.h>
#include <cassert>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    std::uniform_int_distribution<int> Tdist(20, 50);
    int T = Tdist(rng);
    cout << T << "\n";

    std::uniform_real_distribution<double> realdist(-5.0, 5.0);
    std::uniform_real_distribution<double> bdistr(0.3, 3.0);
    std::uniform_int_distribution<int> coef_dist(1, 3);

    for (int tc = 0; tc < T; ++tc) {
        cout << "\n";  // 空行

        int d = int(rng() % 8 + 1);  // 1〜8
        int remaining = d;
        vector<double> realRoots;
        vector<pair<double,double>> pairs; // (a,b)

        // 0.3 補正の距離比較
        auto farFromReal = [&](double x) {
            for (double r : realRoots)
                if (fabs(x - r) < 0.3) return false;
            for (auto [a, b] : pairs)
                if (fabs(x - a) < 0.3) return false;
            return true;
        };

        while (remaining > 0) {
            bool canChooseComp = remaining >= 2;
            bool chooseComp = canChooseComp && (rng() & 1);
            if (!chooseComp) chooseComp = canChooseComp; // force real only when only one root left

            if (chooseComp) {
                double a, b;
                int attempts = 0;
                do {
                    a = realdist(rng);
                    b = bdistr(rng);
                    ++attempts;
                } while (!farFromReal(a) && attempts < 1000);
                pairs.emplace_back(a, b);
                remaining -= 2;
            } else {
                double r;
                int attempts = 0;
                do {
                    r = realdist(rng);
                    ++attempts;
                } while (!farFromReal(r) && attempts < 1000);
                realRoots.push_back(r);
                remaining -= 1;
            }
        }

        // Build monic polynomial
        vector<double> coeff(1, 1.0); // coeff[i] = coeff of x^i

        auto multiply = [&](const vector<double>& a, const vector<double>& b) {
            vector<double> res(a.size() + b.size() - 1, 0.0);
            for (size_t i = 0; i < a.size(); ++i)
                for (size_t j = 0; j < b.size(); ++j)
                    res[i + j] += a[i] * b[j];
            return res;
        };

        for (double r : realRoots) {
            vector<double> factor = { -r, 1.0 };
            coeff = multiply(coeff, factor);
        }
        for (auto [a, b] : pairs) {
            double constTerm = a * a + b * b;
            vector<double> factor = { constTerm, -2.0 * a, 1.0 };
            coeff = multiply(coeff, factor);
        }

        // Multiply leading coefficient (1..3)
        int lead = coef_dist(rng);
        for (double& c : coeff) c *= lead;

        // d の確認
        assert((int)coeff.size() == d + 1);

        cout << d << "\n";
        cout << std::fixed << std::setprecision(10);
        for (int i = 0; i <= d; ++i) {
            if (i) cout << " ";
            cout << coeff[i];
        }
        cout << "\n";
    }
    return 0;
}
