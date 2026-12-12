#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../Math/bit-matrix.hpp"

string read_bits(int n) {
    string s(n, '0');
    for (char& c : s) cin >> c;
    return s;
}

// BitMatrix の積を使わずに、get だけで掛ける
vector<int> apply_naive(const BitMatrix& a, const vector<int>& x) {
    vector<int> y(a.height());
    rep(i, a.height()) rep(j, a.width()) y[i] ^= a.get(i, j) & x[j];
    return y;
}

vector<int> row_vector(const BitMatrix& a, int i) {
    vector<int> v(a.width());
    rep(j, a.width()) v[j] = a.get(i, j);
    return v;
}

void print(const BitMatrix& a) {
    rep(i, a.height()) puts(a.get_row(i).c_str());
}

// 出力: A * B | (同じ大きさなら) A + B | ランク | (正方なら) 行列式と A^e | 解けるか、解空間の次元
// 逆行列・解・基底は A に掛けて確かめ、合わなければ BAD を出す
int main() {
    int T;
    cin >> T;
    while (T--) {
        int h, w, k, e;
        cin >> h >> w >> k >> e;
        BitMatrix a(h, w), b(w, k);
        rep(i, h) a.set_row(i, read_bits(w));
        rep(i, w) {
            string s = read_bits(k);
            rep(j, k) b.set(i, j, s[j] == '1');
        }
        string s = read_bits(h);
        vector<int> v(h);
        rep(i, h) v[i] = s[i] - '0';
        const BitMatrix a0 = a;

        print(a * b);
        if (h == w && w == k) print(a + b);
        printf("rank %d\n", a.rank());
        if (h == w) {
            int det = a.determinant();
            printf("det %d\n", det);
            print(a.pow(e));
            BitMatrix inv = a.inverse();
            if (h > 0 && inv.empty() != (det == 0)) puts("BAD inverse existence");
            if (!inv.empty()) {
                if (inv.height() != h || inv.width() != h) puts("BAD inverse size");
                rep(j, h) {
                    vector<int> x(h), y(h);
                    rep(i, h) x[i] = inv.get(i, j), y[i] = i == j;
                    if (apply_naive(a, x) != y) puts("BAD inverse");
                }
                if (a * inv != BitMatrix::identity(h)) puts("BAD inverse product");
                if (inv.inverse() != a) puts("BAD inverse twice");
            }
        }

        vector<int> x(w);
        rep(j, w) x[j] = (j * j + e) % 3 == 1;
        if (a * x != apply_naive(a, x)) puts("BAD matrix * vector");

        BitMatrix res = a.linear_equation(v);
        if (res.empty()) {
            puts("no");
        } else {
            printf("yes %d\n", res.height() - 1);
            if (res.width() != w) puts("BAD solution size");
            if (apply_naive(a, row_vector(res, 0)) != v) puts("BAD solution");
            BitMatrix basis(res.height() - 1, w);
            for (int i = 1; i < res.height(); i++) {
                if (apply_naive(a, row_vector(res, i)) != vector<int>(h)) puts("BAD kernel");
                basis.set_row(i - 1, res.get_row(i));
            }
            if (basis.rank() != basis.height()) puts("BAD basis");
        }
        if (a != a0) puts("BAD modified");
    }
}
