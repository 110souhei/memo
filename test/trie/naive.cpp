// 愚直解: multiset<string> を持ち、接頭辞の個数と k 番目は全体を順に見て数える
#include <bits/stdc++.h>
using namespace std;

int main() {
    int T;
    cin >> T;
    while (T--) {
        int q;
        cin >> q;
        multiset<string> s;
        while (q--) {
            int t;
            cin >> t;
            if (t == 4) {
                int k;
                cin >> k;
                auto it = s.begin();
                for (int i = 0; i < k; i++) ++it;
                cout << *it << '\n';
            } else if (t == 5) {
                cout << s.size() << '\n';
            } else {
                string x;
                cin >> x;
                if (t == 0) {
                    s.insert(x);
                } else if (t == 1) {
                    auto it = s.find(x);
                    if (it == s.end()) cout << 0 << '\n';
                    else s.erase(it), cout << 1 << '\n';
                } else if (t == 2) {
                    cout << s.count(x) << '\n';
                } else {
                    int c = 0;
                    for (auto& w : s)
                        if (w.compare(0, x.size(), x) == 0) c++;
                    cout << c << '\n';
                }
            }
        }
    }
}
