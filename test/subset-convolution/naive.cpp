// 愚直解: 各 S について部分集合 T を全部たどって f[T] g[S \ T] を足す (O(3^n))
#include <bits/stdc++.h>
using namespace std;

int main() {
    const long long MOD = 998244353;
    int T;
    scanf("%d", &T);
    while (T--) {
        int n;
        scanf("%d", &n);
        int N = 1 << n;
        vector<long long> f(N), g(N);
        for (auto& x : f) scanf("%lld", &x);
        for (auto& x : g) scanf("%lld", &x);
        for (int S = 0; S < N; S++) {
            long long h = 0;
            for (int t = 0; t < N; t++) {
                if ((t & S) != t) continue;
                h = (h + f[t] * g[S ^ t]) % MOD;
            }
            printf("%lld%c", h, S + 1 == N ? '\n' : ' ');
        }
    }
}
