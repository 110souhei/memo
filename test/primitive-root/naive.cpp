// p < 3000: 位数は x^d を d = 1, 2, ... と順に計算し、最小の原始根は g = 1, 2, ... の位数が p - 1 かで探す
// 大きい p: 確かめは sol の中で行うので「big ok」を出す
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

ll order(ll a, ll p) {
    ll d = 1, cur = a;
    while (cur != 1) cur = cur * a % p, d++;
    return d;
}

int main() {
    int T;
    scanf("%d", &T);
    while (T--) {
        ll p, x;
        int k;
        scanf("%lld %lld %d", &p, &x, &k);
        for (int i = 0; i < 2 * k; i++) {
            ll dummy;
            scanf("%lld", &dummy);
        }
        if (p >= 3000) {
            puts("big ok");
            continue;
        }
        ll g = 1;
        while (order(g, p) != p - 1) g++;
        printf("%lld %lld\n", g, order(((x % p) + p) % p, p));
    }
}
