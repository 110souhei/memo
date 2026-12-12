// 愚直解: クエリごとに区間を map で数え直し、個数が最大のもののうち最小の値を選ぶ
#include <bits/stdc++.h>
using namespace std;

int main() {
    int T;
    cin >> T;
    while (T--) {
        int n, q;
        cin >> n >> q;
        vector<long long> a(n);
        for (auto& x : a) cin >> x;
        while (q--) {
            int l, r;
            cin >> l >> r;
            map<long long, int> cnt;
            for (int i = l; i < r; i++) cnt[a[i]]++;
            long long v = 0;
            int c = 0;
            for (auto [x, d] : cnt) if (d > c) v = x, c = d;
            printf("%lld %d\n", v, c);
        }
    }
}
