#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../Math/levinson-durbin.hpp"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        int N;
        cin >> N;
        vector<long long> rll(N);
        for (int i=0;i<N;i++) cin >> rll[i];
        vector<double> r(N);
        for (int i=0;i<N;i++) r[i] = (double)rll[i];
        vector<double> y(N);
        for (int i=0;i<N;i++) {
            int v; cin >> v;
            y[i] = (double)v;
        }
        int p = -1;
        if (N > 1) cin >> p;

        // Solve Toeplitz linear system T x = y
        vector<double> x = toeplitz_solve(r, y);

        for (int i=0;i<N;i++) {
            if (i) putchar(' ');
            printf("%.9f", x[i]);
        }
        putchar('\n');

        // AR coefficients: solve R a = r[1..p] where R is Toeplitz with first
        // column r[0..p-1]
        if (N >= 2) {
            vector<double> rp(r.begin(), r.begin()+p);    // first column of R
            vector<double> rhsA(p);
            for (int i=0;i<p;i++) rhsA[i] = r[i+1];       // RHS vector
            vector<double> a = toeplitz_solve(rp, rhsA);
            double err = r[0];
            for (int j=0;j<p;j++) err -= a[j] * r[j+1];

            for (int i=0;i<p;i++) {
                putchar(' ');
                printf("%.9f", a[i]);
            }
            putchar(' ');
            printf("%.9f", err);
            putchar('\n');
        }
    }
    return 0;
}
