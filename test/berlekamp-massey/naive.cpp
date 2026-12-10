// 長さ L = 0, 1, ... の順に、係数 (mod 3) を全通り試して漸化式になるものを探す。第 N 項は順に計算する
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll P = 998244353;

int main() {
    int T;
    cin >> T;
    while (T--) {
        int n;
        cin >> n;
        vector<int> a(n);
        for (auto& x : a) cin >> x;
        int ans = -1;
        for (int L = 0; L <= n && ans < 0; L++) {
            int total = 1;
            for (int i = 0; i < L; i++) total *= 3;
            for (int m = 0; m < total && ans < 0; m++) {
                vector<int> c(L);
                for (int j = 0, t = m; j < L; j++, t /= 3) c[j] = t % 3;
                bool ok = true;
                for (int i = L; i < n && ok; i++) {
                    int s = 0;
                    for (int j = 1; j <= L; j++) s += c[j - 1] * a[i - j];
                    ok = s % 3 == a[i];
                }
                if (ok) ans = L;
            }
        }
        printf("%d\n", ans);

        int L, N;
        cin >> L >> N;
        vector<ll> c(L), b(L);
        for (auto& x : c) cin >> x;
        for (auto& x : b) cin >> x;
        if (L == 0) {
            printf("0\n");
            continue;
        }
        while ((int)b.size() <= N) {
            ll s = 0;
            int i = b.size();
            for (int j = 1; j <= L; j++) s = (s + c[j - 1] * b[i - j]) % P;
            b.push_back(s);
        }
        printf("%lld\n", b[N]);
    }
}
