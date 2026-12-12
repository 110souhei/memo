// 愚直解: 時刻ごとに成分番号の配列を丸ごと複製して持つ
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
        auto at = [&](int t) -> const vector<int>& { return lab[min(t, (int)lab.size() - 1)]; };
        for (int i = 0; i < q; i++) {
            char c;
            cin >> c;
            if (c == 'u') {
                int a, b;
                cin >> a >> b;
                vector<int> l = lab.back();
                int la = l[a], lb = l[b];
                for (int& x : l)
                    if (x == lb) x = la;
                lab.push_back(l);
                printf("%d\n", (int)(la != lb));
            } else if (c == 's') {
                int t, a, b;
                cin >> t >> a >> b;
                printf("%d\n", (int)(at(t)[a] == at(t)[b]));
            } else if (c == 'l') {
                int t, a;
                cin >> t >> a;
                const auto& l = at(t);
                int mn = n;
                for (int v = 0; v < n; v++)
                    if (l[v] == l[a]) mn = min(mn, v);
                printf("%d\n", mn);
            } else if (c == 'z') {
                int t, a;
                cin >> t >> a;
                const auto& l = at(t);
                printf("%d\n", (int)count(l.begin(), l.end(), l[a]));
            } else {
                int a, b;
                cin >> a >> b;
                int ans = -1;
                for (int t = 0; t < (int)lab.size(); t++)
                    if (lab[t][a] == lab[t][b]) {
                        ans = t;
                        break;
                    }
                printf("%d\n", ans);
            }
        }
    }
}
