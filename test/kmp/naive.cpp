// 定義どおりに全部比べる
#include <bits/stdc++.h>
using namespace std;

int main() {
    int T;
    cin >> T;
    while (T--) {
        string t, p;
        cin >> t >> p;
        if (t == "-") t = "";
        int n = t.size();
        for (int i = 0; i < n; i++) {
            int best = 0;
            for (int k = 1; k <= i; k++) if (t.substr(0, k) == t.substr(i - k + 1, k)) best = k;
            printf("%d ", best);
        }
        printf("|");
        for (int i = 0; i + (int)p.size() <= n; i++) if (t.substr(i, p.size()) == p) printf(" %d", i);
        printf("\n");
    }
}
