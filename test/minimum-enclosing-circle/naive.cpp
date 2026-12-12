// 2 点を直径とする円と、鋭角三角形をなす 3 点の外接円を全て試し、全点を含むものを整数だけで探す。
// (全点を含み、円周上の点だけで中心を囲めている円が最小包含円で、それは 1 つしかない)
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef __int128 LL;

int main() {
    int T;
    cin >> T;
    while (T--) {
        int n;
        cin >> n;
        vector<ll> x(n), y(n);
        for (int i = 0; i < n; i++) cin >> x[i] >> y[i];
        // ベクトル oa, ob の内積と外積
        auto dot = [&](int o, int a, int b) { return (x[a] - x[o]) * (x[b] - x[o]) + (y[a] - y[o]) * (y[b] - y[o]); };
        auto cross = [&](int o, int a, int b) { return (x[a] - x[o]) * (y[b] - y[o]) - (y[a] - y[o]) * (x[b] - x[o]); };
        set<string> ans;
        // f(i): 点 i が円の内なら正、円周上なら 0、外なら負
        auto check = [&](auto f) {
            string s;
            for (int i = 0; i < n; i++) {
                LL v = f(i);
                if (v < 0) return;
                s += v == 0 ? '1' : '0';
            }
            ans.insert(s);
        };
        for (int a = 0; a < n; a++) {
            for (int b = 0; b <= a; b++) {
                check([&](int i) { return (LL)-dot(i, a, b); });
                for (int c = 0; c < b; c++) {
                    if (dot(a, b, c) <= 0 || dot(b, c, a) <= 0 || dot(c, a, b) <= 0) continue;
                    ll d = cross(a, b, c);
                    if (d == 0) continue;
                    check([&](int i) {
                        LL v = (LL)dot(i, a, a) * cross(i, b, c) + (LL)dot(i, b, b) * cross(i, c, a) + (LL)dot(i, c, c) * cross(i, a, b);
                        return d > 0 ? v : -v;
                    });
                }
            }
        }
        if (ans.size() != 1) printf("NAIVE BAD %d\n", (int)ans.size());
        for (auto& s : ans) puts(s.c_str());
    }
}
