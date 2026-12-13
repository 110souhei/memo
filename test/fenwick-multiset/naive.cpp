// ふるい掛けのブラインド・ファースト実装:
//   すべての操作を std::multiset を使い、必要に応じて
//   直線的に要素を走査して答えを求める。
//   生成されるテストは小規模ですが、必要に応じて
//   1e6 件まで対応可能。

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
        multiset<int> ms;
        for (int i = 0; i < q; ++i) {
            int t; long long x;
            cin >> t >> x;
            if (t == 0) {                     // insert
                ms.insert((int)x);
            } else if (t == 1) {               // erase one copy
                auto it = ms.find((int)x);
                if (it != ms.end()) ms.erase(it);
            } else if (t == 2) {               // count
                long long cnt = 0;
                for (auto &v : ms) if (v == (int)x) ++cnt;
                cout << cnt << '\n';
            } else if (t == 3) {               // rank
                long long rank = 0;
                for (auto &v : ms) if (v < (int)x) ++rank;
                cout << rank << '\n';
            } else if (t == 4) {               // kth
                long long k = x;
                if (k >= (long long)ms.size()) {
                    cout << -1 << '\n';
                } else {
                    auto it = ms.begin();
                    advance(it, (size_t)k);
                    cout << *it << '\n';
                }
            } else if (t == 5) {               // size
                cout << (long long)ms.size() << '\n';
            }
        }
    }
    return 0;
}
