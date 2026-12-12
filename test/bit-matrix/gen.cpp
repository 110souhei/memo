#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

mt19937_64 rng;
int rnd(int l, int r) { return l + rng() % (r - l + 1); }

typedef vector<vector<int>> Mat;

Mat mul(const Mat& a, const Mat& b, int w) {
    Mat c(a.size(), vector<int>(w));
    for (int i = 0; i < (int)a.size(); i++)
        for (int k = 0; k < (int)b.size(); k++)
            if (a[i][k])
                for (int j = 0; j < w; j++) c[i][j] ^= b[k][j];
    return c;
}

Mat random_mat(int h, int w, int per) {
    Mat a(h, vector<int>(w));
    for (auto& r : a) for (auto& x : r) x = rnd(0, 99) < per;
    return a;
}

Mat gen_mat(int h, int w) {
    int t = rnd(0, 9);
    if (t == 0) return random_mat(h, w, rnd(0, 1) * 100);  // 全部 0 / 全部 1
    if (t == 1) return random_mat(h, w, rnd(1, 10));
    if (t == 2 || t == 3) {  // ランクが低い
        int k = rnd(0, min(h, w));
        return mul(random_mat(h, k, 50), random_mat(k, w, 50), w);
    }
    if (t == 4 || t == 5) {  // (下三角) * (上三角) を列で並べ替えたもの。正方なら正則
        Mat l(h, vector<int>(h)), u(h, vector<int>(w));
        for (int i = 0; i < h; i++) for (int j = 0; j <= i; j++) l[i][j] = i == j || rnd(0, 1);
        for (int i = 0; i < h; i++) for (int j = i; j < w; j++) u[i][j] = i == j || rnd(0, 1);
        Mat a = mul(l, u, w);
        vector<int> p(w);
        iota(p.begin(), p.end(), 0);
        shuffle(p.begin(), p.end(), rng);
        Mat b = a;
        for (int i = 0; i < h; i++) for (int j = 0; j < w; j++) b[i][j] = a[i][p[j]];
        return b;
    }
    if (t == 6) {  // 置換行列 (ときどき 1 行消す)
        Mat a(h, vector<int>(w));
        vector<int> p(max(h, w));
        iota(p.begin(), p.end(), 0);
        shuffle(p.begin(), p.end(), rng);
        for (int i = 0; i < h; i++) if (p[i] < w) a[i][p[i]] = 1;
        if (h && rnd(0, 2) == 0) a[rnd(0, h - 1)].assign(w, 0);
        return a;
    }
    return random_mat(h, w, 50);
}

void print(const Mat& a) {
    for (auto& r : a) {
        for (int x : r) putchar('0' + x);
        puts("");
    }
}

int main(int argc, char** argv) {
    ll seed = atoll(argv[1]);
    rng.seed(seed);
    bool big = seed % 3 == 0;  // 列数が 64 の倍数の前後
    auto size = [&]() {
        if (!big) return rnd(0, 6);
        static const vector<int> v = {1, 7, 8, 9, 62, 63, 64, 65, 66, 100, 127, 128, 129, 130};
        return v[rnd(0, (int)v.size() - 1)];
    };
    int T = big ? 4 : 60;
    printf("%d\n", T);
    while (T--) {
        int h = size(), w = rnd(0, 1) ? h : size(), k = size();
        int e = rnd(0, 3) ? rnd(0, big ? 6 : 40) : rnd(0, 1);
        // h w k e、A (h x w)、B (w x k)、b (長さ h)
        printf("%d %d %d %d\n", h, w, k, e);
        Mat a = gen_mat(h, w), b = gen_mat(w, k), v = random_mat(1, h, 50);
        if (rnd(0, 2)) {  // 解がある
            Mat x = random_mat(w, 1, 50), y = mul(a, x, 1);
            for (int i = 0; i < h; i++) v[0][i] = y[i][0];
        }
        print(a);
        print(b);
        print(v);
    }
}
