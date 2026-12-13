// 使い方: gen <seed>
// 出力: 
//   1 行目: テストケース数 T (20〜50)
//   2 行目以降: それぞれのテストケースは空行で区切られ、1 行に以下を空白で区切って出力
//     function_type [parameters] a b
//   function_type: 0=多項式, 1=sin(kx), 2=cos(kx), 3=exp(kx), 4=1/(1 + k x²)
//   多項式の場合: degree (0〜6) とその次数分の係数 (ほぼ-5〜5) を最高次から定数まで順に出力
//   sin, cos, exp, 1/(1 + k x²) の場合: 1 行目に k (1〜3) を出力
//   a,b は区間端点。区間は [-3, 3] の範囲で 1 桁の小数で出力（例: -2.3 1.0）
// sol.cpp と naive.cpp はこれらを読み取り、`integrate` と `gauss_legendre(f, a, b, 200)` を呼び出す
//
// 答え:
//   各テストケースごとに 1 行に 2 個の数を 9 桁の小数で空白で区切って出力
//   最初の数: `integrate` の結果
//   二番目の数: `gauss_legendre(f, a, b, 200)` の結果
//   例: 1.234567890 1.234567890
//
// 生成されるケースは T 個で、各ケースは下記の構成になっている:
//   0 d c_d ... c_0 a b          (多項式)
//   1 k a b                       (sin)
//   2 k a b                       (cos)
//   3 k a b                       (exp)
//   4 k a b                       (1/(1+kx²))

#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    uniform_int_distribution<int> typeDist(0, 4);   // 0: poly, 1: sin, 2: cos, 3: exp, 4: rational
    uniform_int_distribution<int> degDist(0, 6);    // degree of polynomial
    uniform_int_distribution<int> coeffDist(-5, 5); // coefficients
    uniform_int_distribution<int> kDist(1, 3);      // k for sin/cos/exp/rational
    uniform_int_distribution<int> intervalIntDist(-30, 30); // endpoints *10

    int T = rng() % 31 + 20; // 20 to 50
    printf("%d\n", T);

    for (int t = 0; t < T; ++t) {
        printf("\n"); // empty line before each case

        int type = typeDist(rng);
        double a = intervalIntDist(rng) / 10.0;
        double b = intervalIntDist(rng) / 10.0;

        if (type == 0) { // polynomial
            int deg = degDist(rng);
            printf("0 %d", deg);
            for (int i = 0; i <= deg; ++i) {
                int coeff = coeffDist(rng);
                printf(" %d", coeff);
            }
        } else { // sin, cos, exp, rational
            int k = kDist(rng);
            printf("%d %d", type, k);
        }
        printf(" %.1f %.1f\n", a, b);
    }
    return 0;
}
