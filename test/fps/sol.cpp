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
#include "../../Math/fps.hpp"

using fps = FPS<mint>;

void print(const fps& f) {
    printf("%d:", (int)f.size());
    for (auto x : f) printf(" %d", x.val());
    printf("\n");
}

// A, B から作った式で各操作を試す
int main() {
    int T;
    cin >> T;
    while (T--) {
        int n, m, z;
        ll k, N;
        cin >> n >> m >> k >> z >> N;
        fps A(n), B(m);
        for (auto& x : A) cin >> x;
        for (auto& x : B) cin >> x;
        fps Fi = A, F1 = A, F0 = A, Fz = A;
        if (Fi[0] == 0) Fi[0] = 1;
        F1[0] = 1, F0[0] = 0;
        for (int i = 0; i < z; i++) Fz[i] = 0;

        print(A * B);
        print(Fi.inv());
        print(F1.log());
        print(F0.exp());
        print(Fz.pow(k));
        auto [q, r] = A.divmod(B);
        print(q);
        print(r);
        printf("%d\n", fps::nth_term(B, Fi, N).val());
        printf("%d\n", A.eval(B[0]).val());
    }
}
