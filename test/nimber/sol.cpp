#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../Math/nimber.hpp"

typedef unsigned long long u64;
u64 mix(u64 z) {
    z += 0x9e3779b97f4a7c15ULL;
    z = (z ^ (z >> 30)) * 0xbf58476d1ce4e5b9ULL;
    z = (z ^ (z >> 27)) * 0x94d049bb133111ebULL;
    return z ^ (z >> 31);
}

// 出力: クエリごとの答え。体の性質 (結合律、分配律、逆元、平方根、部分体) は中で確かめ、だめなら BAD を出す
int main() {
    int T;
    cin >> T;
    rep(qi, T) {
        int ty;
        u64 ua, ub;
        cin >> ty >> ua >> ub;
        Nimber a = ua, b = ub, c = mix(ua * 31 + ub + qi), d = mix(ua ^ ub ^ qi), one = 1, zero = 0;
        if (ty == 0) {
            Nimber ab = a * b;
            if (ab != b * a) puts("BAD comm");
            if (ab * c != a * (b * c)) puts("BAD assoc");
            if (a * (b + c) != ab + a * c) puts("BAD distr");
            if ((c * d) * (a + b) != c * (d * a) + (c * d) * b) puts("BAD distr2");
            if (a * one != a || a * zero != zero || a - b != a + b || -a != a) puts("BAD unit");
            // 2^(2^k) 未満どうしの積は 2^(2^k) 未満 (部分体)
            for (int k = 0; k < 6; k++) {
                u64 lim = 1ULL << (1 << k);
                if (ua < lim && ub < lim && ab.x >= lim) puts("BAD subfield");
            }
            Nimber e = a;
            e *= b, e /= c;
            if (e * c != ab) puts("BAD div");
            cout << ab << '\n';
        } else if (ty == 1) {
            Nimber p = a.pow(ub);
            if (ub != ~0ULL && p * a != a.pow(ub + 1)) puts("BAD pow");
            if (ua != 0 && a.pow(~0ULL) != one) puts("BAD order");
            if (a.pow(0) != one || a.pow(1) != a || a.pow(2) != a * a) puts("BAD pow small");
            cout << p << '\n';
        } else if (ty == 2) {
            Nimber i = a.inv();
            if (a * i != one || i.inv() != a) puts("BAD inv");
            if (one / a != i) puts("BAD inv div");
            cout << i << '\n';
        } else if (ty == 3) {
            Nimber q = a / b;
            if (q * b != a) puts("BAD div");
            cout << q << '\n';
        } else {
            Nimber s = a.sqrt();
            if (s * s != a || (a * a).sqrt() != a || (c * c).sqrt() != c) puts("BAD sqrt");
            cout << s << '\n';
        }
    }
}
