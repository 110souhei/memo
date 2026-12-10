// 使い方: gen <seed>
// 出力: N M / A / B / Q / クエリ
//   1 i j          : A[0, i) と B[0, j) の値の集合が一致するか
//   2 l1 r1 l2 r2  : A[l1, r1) と B[l2, r2) が多重集合として一致するか
// Yes が十分出るように、B は A を並べ替えて少しだけ変えたものにし、区間の長さもそろえやすくする
#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    auto rnd = [&](long long lo, long long hi) { return lo + (long long)(rng() % (hi - lo + 1)); };
    int n = rnd(1, 30);
    long long v = rnd(1, 6);
    bool huge = rng() % 3 == 0;  // 値が大きい・負のケース
    vector<long long> vals(v);
    for (auto& x : vals) x = huge ? rnd(-1000000000000000000LL, 1000000000000000000LL) : rnd(0, 10);
    vector<long long> a(n);
    for (auto& x : a) x = vals[rng() % v];
    vector<long long> b = a;
    shuffle(b.begin(), b.end(), rng);
    for (auto& x : b) if (rng() % 8 == 0) x = vals[rng() % v];
    int m = b.size();
    printf("%d %d\n", n, m);
    for (auto x : a) printf("%lld ", x);
    printf("\n");
    for (auto x : b) printf("%lld ", x);
    printf("\n");
    int q = 60;
    printf("%d\n", q);
    while (q--) {
        if (rng() % 2) {
            printf("1 %lld %lld\n", rnd(0, n), rnd(0, m));
        } else {
            int len = rnd(0, min(n, m));
            int l1 = rnd(0, n - len), l2 = rnd(0, m - len);
            int r1 = l1 + len, r2 = l2 + len;
            if (rng() % 4 == 0) r2 = rnd(l2, m);  // 長さが違うこともある
            printf("2 %d %d %d %d\n", l1, r1, l2, r2);
        }
    }
}
