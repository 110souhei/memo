// 全ての部分文字列を set (出現回数つきなので map) に入れて数える
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {
    int T;
    cin >> T;
    while (T--) {
        string s, t;
        int k;
        cin >> s >> t >> k;
        if (s == "-") s = "";
        if (t == "-") t = "";
        int n = s.size();
        for (int p = 1; p <= n; p++) {
            set<string> st;
            for (int i = 0; i < p; i++) for (int j = i + 1; j <= p; j++) st.insert(s.substr(i, j - i));
            printf("%d ", (int)st.size());
        }
        printf("|\n");
        map<string, ll> cnt;
        for (int i = 0; i < n; i++) for (int j = i + 1; j <= n; j++) cnt[s.substr(i, j - i)]++;
        ll sq = 0;
        for (auto& [u, c] : cnt) sq += c * c;
        printf("%lld\n", sq);
        for (int i = 0; i < k; i++) {
            string q;
            cin >> q;
            ll c = cnt.count(q) ? cnt[q] : 0;
            printf("%d %lld\n", c > 0 ? 1 : 0, c);
        }
        int best = 0;
        for (int i = 0; i < (int)t.size(); i++) for (int j = i + 1; j <= (int)t.size(); j++) if (cnt.count(t.substr(i, j - i))) best = max(best, j - i);
        printf("%d\n", best);
    }
}
