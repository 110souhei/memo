// ジェネレータが入力に書いた素因数分解 (作るときに使った素数) をそのまま出す
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {
    int T;
    cin >> T;
    while (T--) {
        ll n;
        int k;
        cin >> n >> k;
        vector<pair<ll, int>> f(k);
        for (auto& [p, e] : f) cin >> p >> e;
        printf("%d", (int)(k == 1 && f[0].second == 1));
        for (auto [p, e] : f) printf(" %lld^%d", p, e);
        printf("\n");
    }
}
