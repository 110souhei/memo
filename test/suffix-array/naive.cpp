// 接尾辞を文字列のまま並べ、部分文字列は set で数える
#include <bits/stdc++.h>
using namespace std;

int main() {
    int T;
    cin >> T;
    while (T--) {
        string s;
        cin >> s;
        if (s == "-") s = "";
        int n = s.size();
        vector<int> sa(n);
        iota(sa.begin(), sa.end(), 0);
        sort(sa.begin(), sa.end(), [&](int a, int b) { return s.substr(a) < s.substr(b); });
        printf("%d:", n);
        for (int x : sa) printf(" %d", x);
        printf(" |");
        for (int i = 0; i + 1 < n; i++) {
            int a = sa[i], b = sa[i + 1], h = 0;
            while (a + h < n && b + h < n && s[a + h] == s[b + h]) h++;
            printf(" %d", h);
        }
        set<string> st;
        for (int i = 0; i < n; i++) for (int j = i + 1; j <= n; j++) st.insert(s.substr(i, j - i));
        printf(" | %d\n", (int)st.size());
    }
}
