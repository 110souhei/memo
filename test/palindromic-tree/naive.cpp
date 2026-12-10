// 全ての部分文字列を見て、回文なら数える
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {
    int T;
    cin >> T;
    while (T--) {
        string s;
        cin >> s;
        int n = s.size();
        map<string, ll> cnt;
        vector<int> best(n, 0);
        for (int l = 0; l < n; l++) for (int r = l + 1; r <= n; r++) {
            string t = s.substr(l, r - l);
            if (t != string(t.rbegin(), t.rend())) continue;
            cnt[t]++;
            best[r - 1] = max(best[r - 1], r - l);
        }
        printf("%d\n", (int)cnt.size());
        for (int x : best) printf("%d ", x);
        printf("\n");
        for (auto& [p, c] : cnt) printf("%s:%lld ", p.c_str(), c);
        printf("\n");
    }
}
