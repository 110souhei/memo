#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../Math/matrix.hpp"

using u64 = unsigned long long;
using M = Matrix<u64>;

M read(int h, int w) {
    M a(h, w);
    for (int i = 0; i < h; i++) for (int j = 0; j < w; j++) cin >> a[i][j];
    return a;
}

void print(const M& a) {
    for (int i = 0; i < a.height(); i++) {
        for (int j = 0; j < a.width(); j++) printf("%llu ", a[i][j]);
        printf("\n");
    }
}

int main() {
    int t;
    cin >> t;
    while (t--) {
        int h, m, w, e;
        cin >> h >> m >> w >> e;
        M A = read(h, m), B = read(m, w), C = read(h, m), D = read(m, m);
        vector<u64> v(m);
        for (auto& x : v) cin >> x;
        print(A * B);
        print(A + C);
        print(A - C);
        print(D.pow(e));
        for (u64 x : A * v) printf("%llu ", x);
        printf("\n");
        // 複合代入と演算子が同じ結果になるか
        M X = A;
        X *= B;
        if (X != A * B) puts("*= mismatch");
    }
}
