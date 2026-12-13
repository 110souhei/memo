/*  Naïve bit‑vector implementation that answers queries by brute force */
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        int n, q;
        cin >> n >> q;
        int k;
        cin >> k;
        vector<bool> bit(n, false);
        for (int i = 0; i < k; ++i) {
            int pos; cin >> pos;
            bit[pos] = true;
        }
        for (int i = 0; i < q; ++i) {
            string cmd; int x;
            cin >> cmd >> x;
            if (cmd == "G") {
                cout << (int)bit[x] << "\n";
            } else if (cmd == "R1") {
                int cnt = 0;
                for (int j = 0; j < x; ++j) if (bit[j]) ++cnt;
                cout << cnt << "\n";
            } else if (cmd == "R0") {
                int cnt = 0;
                for (int j = 0; j < x; ++j) if (!bit[j]) ++cnt;
                cout << cnt << "\n";
            } else if (cmd == "S1") {
                if (x < 0) { cout << -1 << "\n"; continue; }
                int seen = 0, ans = -1;
                for (int j = 0; j < n; ++j) {
                    if (bit[j]) {
                        if (seen == x) { ans = j; break; }
                        ++seen;
                    }
                }
                cout << ans << "\n";
            } else if (cmd == "S0") {
                if (x < 0) { cout << -1 << "\n"; continue; }
                int seen = 0, ans = -1;
                for (int j = 0; j < n; ++j) {
                    if (!bit[j]) {
                        if (seen == x) { ans = j; break; }
                        ++seen;
                    }
                }
                cout << ans << "\n";
            }
        }
    }
    return 0;
}
