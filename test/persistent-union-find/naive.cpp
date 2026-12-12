// 愚直解: 版ごとに成分番号の配列を丸ごと複製して持つ
#include <bits/stdc++.h>
using namespace std;

int main() {
    int T;
    cin >> T;
    while (T--) {
        int n, q;
        cin >> n >> q;
        vector<vector<int>> lab(1, vector<int>(n));
        iota(lab[0].begin(), lab[0].end(), 0);
        for (int i = 0; i < q; i++) {
            char c;
            cin >> c;
            if (c == 'u') {
                int k, a, b;
                cin >> k >> a >> b;
                vector<int> l = lab[k];
                int la = l[a], lb = l[b];
                for (int& x : l)
                    if (x == lb) x = la;
                lab.push_back(l);
                printf("%d\n", (int)(la != lb));
            } else if (c == 's') {
                int k, a, b;
                cin >> k >> a >> b;
                printf("%d\n", (int)(lab[k][a] == lab[k][b]));
            } else if (c == 'l') {
                int k, a;
                cin >> k >> a;
                const auto& l = lab[k];
                int mn = n;
                for (int v = 0; v < n; v++)
                    if (l[v] == l[a]) mn = min(mn, v);
                printf("%d\n", mn);
            } else {
                int k, a;
                cin >> k >> a;
                const auto& l = lab[k];
                printf("%d\n", (int)count(l.begin(), l.end(), l[a]));
            }
        }
    }
}
