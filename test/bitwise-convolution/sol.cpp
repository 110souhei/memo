#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../Math/bitwise-convolution.hpp"

// 出力: and / or / xor / subset 畳み込みの結果を 1 行ずつ。
// 各変換を逆変換で戻すと元に戻るかも確かめる
int main() {
    int T;
    cin >> T;
    while (T--) {
        int k;
        cin >> k;
        int n = 1 << k;
        vector<ll> a(n), b(n);
        for (auto& x : a) cin >> x;
        for (auto& x : b) cin >> x;
        auto c = a;
        subset_zeta(c), subset_mobius(c);
        if (c != a) puts("BAD subset");
        superset_zeta(c), superset_mobius(c);
        if (c != a) puts("BAD superset");
        walsh_hadamard(c), walsh_hadamard(c, true);
        if (c != a) puts("BAD hadamard");
        for (auto& v : {and_convolution(a, b), or_convolution(a, b), xor_convolution(a, b), subset_convolution(a, b)}) {
            for (ll x : v) printf("%lld ", x);
            printf("\n");
        }
    }
}
