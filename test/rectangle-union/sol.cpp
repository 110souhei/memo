#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../Geometry/rectangle-union.hpp"

// 出力: 各ケース 1 行「和集合の面積 / j 枚以上重なる面積 (j = 1..k)」
// rectangle_cover_areas と rectangle_union_area(rects, j) が一致するかは中で確かめ、だめなら BAD を出す
int main() {
    int T;
    cin >> T;
    while (T--) {
        int n, k;
        cin >> n >> k;
        vector<array<ll, 4>> rs(n);
        for (auto& r : rs) cin >> r[0] >> r[1] >> r[2] >> r[3];
        auto res = rectangle_cover_areas(rs, k);
        if ((int)res.size() != k + 1 || res[0] != 0) puts("BAD size");
        for (int j = 1; j <= k; j++) {
            if (rectangle_union_area(rs, j) != res[j]) puts("BAD scalar");
        }
        printf("%lld", rectangle_union_area(rs));
        for (int j = 1; j <= k; j++) printf(" %lld", res[j]);
        puts("");
    }
}
