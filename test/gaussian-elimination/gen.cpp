// 使い方: gen <seed>
// 出力: T / 各ケース「p h w / A (h 行 w 列、成分は 0 から p-1) / b (長さ h)」。p は 3 か 5
#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    int T = 30;
    printf("%d\n", T);
    while (T--) {
        int p = rng() % 2 ? 3 : 5;
        int h = 1 + rng() % 5, w = 1 + rng() % (p == 3 ? 5 : 4);
        if (rng() % 3 == 0) w = min(h, p == 3 ? 5 : 4), h = w;   // 正方行列を多めに
        int zero = rng() % 3;   // 0 の多さ
        vector<vector<int>> a(h, vector<int>(w));
        for (auto& row : a) for (auto& x : row) x = (int)(rng() % 3) < zero ? 0 : rng() % p;
        if (h >= 2 && rng() % 3 == 0) {   // ある行を他の行の組み合わせにする
            int i = rng() % h, j = rng() % h, k = rng() % p;
            if (i != j) for (int c = 0; c < w; c++) a[i][c] = (a[i][c] * 0 + a[j][c] * k) % p;
        }
        printf("%d %d %d\n", p, h, w);
        for (auto& row : a) { for (int x : row) printf("%d ", x); printf("\n"); }
        for (int i = 0; i < h; i++) printf("%d ", (int)(rng() % p));
        printf("\n");
    }
}
