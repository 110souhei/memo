#include <bits/stdc++.h>
using namespace std;

// std::set で持つ
int main() {
    int T;
    cin >> T;
    while (T--) {
        int n, q, mode;
        cin >> n >> q >> mode;
        set<int> st;
        if (mode == 1 && n > 0) {
            string s;
            cin >> s;
            for (int i = 0; i < n; i++) if (s[i] == '1') st.insert(st.end(), i);
        }
        while (q--) {
            int c, a, b;
            cin >> c >> a >> b;
            if (c == 0) cout << st.insert(a).second;
            if (c == 1) cout << st.erase(a);
            if (c == 2) cout << st.count(a);
            if (c == 3) cout << st.size() << ' ' << st.empty();
            if (c == 4) {
                auto it = st.lower_bound(a);
                cout << (it == st.end() ? n : *it);
            }
            if (c == 5) {
                auto it = st.upper_bound(a);
                cout << (it == st.begin() ? -1 : *--it);
            }
            if (c == 6) cout << (st.empty() ? n : *st.begin());
            if (c == 7) cout << (st.empty() ? -1 : *st.rbegin());
            if (c >= 8) {
                long long num = 0, hash = 0;
                auto it = st.lower_bound(a);
                while (it != st.end() && *it < b) {
                    num++;
                    hash = (hash * 1000003 + *it + 1) % 998244353;
                    if (c == 9) it = st.erase(it);
                    else ++it;
                }
                cout << num << ' ' << hash;
            }
            cout << '\n';
        }
        cout << st.size() << '\n';
    }
}
