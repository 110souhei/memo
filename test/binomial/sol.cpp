#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../Math/modint.hpp"
#include "../../Math/binomial.hpp"

// 2 つの法で C, P, H, catalan(n), inv(n) (n >= 1 のとき) を出す。表は小さく作って自動で伸ばす
template <typename M>
void run(Binomial<M>& b, int n, int k) {
    printf("%d %d %d %d %d ", b.C(n, k).val(), b.P(n, k).val(), b.H(n, k).val(), b.catalan(n).val(), n >= 1 ? b.inv(n).val() : -1);
}

int main() {
    int q;
    cin >> q;
    Binomial<mint> b1;
    Binomial<ModInt<1000000007>> b2(3);
    while (q--) {
        int n, k;
        cin >> n >> k;
        run(b1, n, k);
        run(b2, n, k);
        printf("\n");
    }
}
