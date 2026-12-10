// 成分の番号の配列を持ち、併合のたびに配列ごと履歴に積む
#include <bits/stdc++.h>
using namespace std;

int main() {
    int T;
    cin >> T;
    while (T--) {
        int n, q;
        cin >> n >> q;
        vector<int> id(n);
        iota(id.begin(), id.end(), 0);
        vector<vector<int>> hist;
        vector<int> snaps;
        while (q--) {
            char c;
            cin >> c;
            if (c == 'u') {
                int a, b;
                cin >> a >> b;
                hist.push_back(id);
                int x = id[a], y = id[b];
                for (auto& v : id) if (v == y) v = x;
                printf("%d\n", x != y ? 1 : 0);
            } else if (c == 'z') {
                id = hist.back();
                hist.pop_back();
            } else if (c == 's') {
                snaps.push_back(hist.size());
            } else if (c == 'r') {
                while ((int)hist.size() > snaps.back()) id = hist.back(), hist.pop_back();
                snaps.pop_back();
            } else {
                int a, b;
                cin >> a >> b;
                set<int> comps(id.begin(), id.end());
                printf("%d %d %d\n", id[a] == id[b] ? 1 : 0, (int)count(id.begin(), id.end(), id[a]), (int)comps.size());
            }
        }
    }
}
