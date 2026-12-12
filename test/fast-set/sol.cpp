#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../DataStructure/fast-set.hpp"

int main() {
    int T;
    cin >> T;
    while (T--) {
        int n, q, mode;
        cin >> n >> q >> mode;
        FastSet st(n);
        if (mode == 1) {
            string s;
            if (n > 0) cin >> s;
            st = FastSet(s);
        }
        while (q--) {
            int c, a, b;
            cin >> c >> a >> b;
            if (c == 0) cout << st.insert(a);
            if (c == 1) cout << st.erase(a);
            if (c == 2) cout << st.contains(a);
            if (c == 3) cout << st.size() << ' ' << st.empty();
            if (c == 4) cout << st.next(a);
            if (c == 5) cout << st.prev(a);
            if (c == 6) cout << st.min();
            if (c == 7) cout << st.max();
            if (c >= 8) {
                // 8: 列挙だけ、9: 列挙しながら消す
                ll num = 0, hash = 0;
                st.enumerate(a, b, [&](int i) {
                    num++;
                    hash = (hash * 1000003 + i + 1) % mod;
                    if (c == 9) st.erase(i);
                });
                cout << num << ' ' << hash;
            }
            cout << '\n';
        }
        cout << st.size() << '\n';
    }
}
