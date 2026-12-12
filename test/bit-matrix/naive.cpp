#include <bits/stdc++.h>
using namespace std;

typedef vector<vector<int>> Mat;

Mat read_mat(int h, int w) {
    Mat a(h, vector<int>(w));
    for (auto& r : a) for (auto& x : r) {
        char c;
        cin >> c;
        x = c - '0';
    }
    return a;
}

void print(const Mat& a) {
    for (auto& r : a) {
        for (int x : r) putchar('0' + x);
        puts("");
    }
}

// 定義どおりの積 (w は b の列数)
Mat mul(const Mat& a, const Mat& b, int w) {
    Mat c(a.size(), vector<int>(w));
    for (size_t i = 0; i < a.size(); i++)
        for (int j = 0; j < w; j++) {
            int s = 0;
            for (size_t k = 0; k < b.size(); k++) s += a[i][k] * b[k][j];
            c[i][j] = s % 2;
        }
    return c;
}

// 1 要素ずつの掃き出しによるランク
int rank_gauss(Mat a, int w) {
    int h = a.size(), r = 0;
    for (int c = 0; c < w; c++) {
        int p = r;
        while (p < h && !a[p][c]) p++;
        if (p == h) continue;
        swap(a[p], a[r]);
        for (int i = r + 1; i < h; i++)
            if (a[i][c])
                for (int j = 0; j < w; j++) a[i][j] ^= a[r][j];
        r++;
    }
    return r;
}

int main() {
    int T;
    cin >> T;
    while (T--) {
        int h, w, k, e;
        cin >> h >> w >> k >> e;
        Mat a = read_mat(h, w), b = read_mat(w, k), v = read_mat(1, h);
        print(mul(a, b, k));
        if (h == w && w == k) {
            Mat c = a;
            for (int i = 0; i < h; i++) for (int j = 0; j < w; j++) c[i][j] = (a[i][j] + b[i][j]) % 2;
            print(c);
        }

        int rank = 0, det = 0;
        bool solvable;
        if (h <= 6 && w <= 6) {
            // 全ての x について A x を列挙する。像の大きさは 2^ランク
            set<vector<int>> image;
            for (int s = 0; s < 1 << w; s++) {
                vector<int> y(h);
                for (int i = 0; i < h; i++)
                    for (int j = 0; j < w; j++) y[i] ^= a[i][j] & (s >> j);
                image.insert(y);
            }
            while ((1 << rank) < (int)image.size()) rank++;
            solvable = image.count(v[0]);
            if (h == w) {  // 置換の総和 (mod 2 なので符号は要らない)
                vector<int> p(h);
                iota(p.begin(), p.end(), 0);
                do {
                    int t = 1;
                    for (int i = 0; i < h; i++) t &= a[i][p[i]];
                    det ^= t;
                } while (next_permutation(p.begin(), p.end()));
            }
        } else {
            rank = rank_gauss(a, w);
            Mat c = a;
            for (int i = 0; i < h; i++) c[i].push_back(v[0][i]);
            solvable = rank_gauss(c, w + 1) == rank;
            det = h == w && rank == h;
        }
        printf("rank %d\n", rank);
        if (h == w) {
            printf("det %d\n", det);
            Mat p(h, vector<int>(h));
            for (int i = 0; i < h; i++) p[i][i] = 1;
            for (int i = 0; i < e; i++) p = mul(p, a, h);
            print(p);
        }
        if (solvable) printf("yes %d\n", w - rank);
        else puts("no");
    }
}
