#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../Math/cholesky.hpp"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        int n;
        cin >> n;
        vector<vector<double>> a(n, vector<double>(n));
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < n; ++j) {
                long long v;
                cin >> v;
                a[i][j] = (double)v;
            }
        }
        vector<double> b(n);
        for (int i = 0; i < n; ++i) {
            long long v;
            cin >> v;
            b[i] = (double)v;
        }
        Cholesky ch(a);
        int ok = ch.ok() ? 1 : 0;
        printf("%d\n", ok);
        if (!ok) {
            printf("-inf\n");
            for (int i = 0; i < n; ++i) {
                if (i) printf(" ");
                printf("0.000000000");
            }
            printf("\n");
        } else {
            double ld = ch.log_det();
            printf("%.9f\n", ld);
            vector<double> sol = ch.solve(b);
            for (int i = 0; i < n; ++i) {
                if (i) printf(" ");
                printf("%.9f", sol[i]);
            }
            printf("\n");
        }
    }
    return 0;
}
