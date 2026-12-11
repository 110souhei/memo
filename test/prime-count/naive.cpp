// エラトステネスの篩で全ての v <= max N の π(v) と素数の和を前計算する
#include <bits/stdc++.h>
using namespace std;

int main() {
    int T;
    cin >> T;
    vector<long long> ns(T);
    for (auto& n : ns) cin >> n;
    long long mx = 1;
    for (auto n : ns) mx = max(mx, n);
    vector<bool> comp(mx + 1, false);
    vector<long long> cnt(mx + 1, 0);
    vector<unsigned long long> sum(mx + 1, 0);
    for (long long i = 2; i <= mx; i++) {
        if (!comp[i]) for (long long j = i * i; j <= mx; j += i) comp[j] = true;
        cnt[i] = cnt[i - 1] + !comp[i];
        sum[i] = sum[i - 1] + (comp[i] ? 0 : i);
    }
    for (auto n : ns) {
        unsigned long long h1 = 0, h2 = 0;
        // floor(n / i) の値を i = 1, 2, ... の順 (値の降順) に、値ごとに 1 回ずつ
        long long prev = -1;
        for (long long i = 1; i <= n; i++) {
            long long v = n / i;
            if (v == prev) continue;
            prev = v;
            h1 = h1 * 1000003 + (unsigned long long)cnt[v];
            h2 = h2 * 1000003 + sum[v];
        }
        printf("%lld %llu %llu %llu\n", cnt[n], sum[n], h1, h2);
    }
}
