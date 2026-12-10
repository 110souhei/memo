// 各クエリの区間をそのまま見る
#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;

int main() {
    int n, q;
    cin >> n >> q;
    vector<int> a(n);
    for (auto& x : a) cin >> x;
    while (q--) {
        int l, r;
        cin >> l >> r;
        set<int> s(a.begin() + l, a.begin() + r);
        ull h = 0;
        for (int i = l; i < r; i++) h = h * 1000003 + a[i] + 1;
        printf("%d %llu\n", (int)s.size(), h);
    }
}
