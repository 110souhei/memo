#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../Math/prime-count.hpp"

string to_str(__int128 x) {
    if (x == 0) return "0";
    bool neg = x < 0;
    if (neg) x = -x;
    string s;
    while (x > 0) s += char('0' + x % 10), x /= 10;
    if (neg) s += '-';
    reverse(s.begin(), s.end());
    return s;
}

// 出力: π(N) / N 以下の素数の和 / 全ての v = floor(N / i) (降順) での π(v) のハッシュ / 同じく和 (下位 64 bit) のハッシュ
int main() {
    int T;
    cin >> T;
    while (T--) {
        ll n;
        cin >> n;
        PrimeCount pc(n);
        PrimeSum ps(n);
        if (pc(n) != prime_count(n) || ps(n) != prime_sum(n)) puts("BAD wrapper");
        if (pc(0) != 0 || ps(0) != 0) puts("BAD zero");
        unsigned long long h1 = 0, h2 = 0;
        for (ll l = 1; l <= n; l = n / (n / l) + 1) {
            ll v = n / l;
            h1 = h1 * 1000003 + (unsigned long long)pc(v);
            h2 = h2 * 1000003 + (unsigned long long)ps(v);
        }
        printf("%lld %s %llu %llu\n", prime_count(n), to_str(prime_sum(n)).c_str(), h1, h2);
    }
}
