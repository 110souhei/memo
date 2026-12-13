// Naive brute‑force solution: for each query, scan all points and sum w if it lies in the rectangle.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int T;
    if (!(cin >> T)) return 0;
    for (int tc = 0; tc < T; ++tc) {
        int N, Q;
        cin >> N >> Q;
        vector<array<long long, 3>> pts(N);
        for (int i = 0; i < N; ++i) {
            long long x, y, w;
            cin >> x >> y >> w;
            pts[i] = {x, y, w};
        }
        for (int qi = 0; qi < Q; ++qi) {
            long long l, d, r, u;
            cin >> l >> d >> r >> u;
            long long sum = 0;
            for (auto &p : pts) {
                long long x = p[0], y = p[1], w = p[2];
                if (l <= x && x < r && d <= y && y < u) sum += w;
            }
            cout << sum << '\n';
        }
    }
    return 0;
}
