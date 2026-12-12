#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    auto rnd = [&](int l, int r) { return (int)(rng() % (r - l + 1)) + l; };
    auto random_string = [&](int n, int k) {
        string s(n, 'a');
        for (char& c : s) c += rnd(0, k - 1);
        return s;
    };
    int T = 40;
    printf("%d\n", T);
    for (int t = 0; t < T; t++) {
        string s;
        int type = t < 4 ? t : rnd(4, 9);
        if (type == 0) {
            // 空文字列
        } else if (type == 1) {
            s = random_string(rnd(1, 3), 2);
        } else if (type == 2) {
            s = string(rnd(1, 40), 'a');
        } else if (type == 3 || type == 4) {
            // フィボナッチ文字列の部分文字列
            string x = "a", y = "ab";
            while ((int)y.size() < 100) {
                string z = y + x;
                x = y;
                y = z;
            }
            s = y.substr(type == 3 ? 0 : rnd(0, 40), rnd(1, 40));
        } else if (type <= 6) {
            s = random_string(rnd(1, 40), rnd(1, 3));
        } else if (type == 7) {
            // 周期的な文字列を数文字だけ書き換える
            string u = random_string(rnd(1, 8), rnd(1, 3));
            int n = rnd(1, 40);
            for (int i = 0; i < n; i++) s += u[i % u.size()];
            for (int c = rnd(0, 2); c > 0; c--) s[rnd(0, n - 1)] = 'a' + rnd(0, 2);
        } else if (type == 8) {
            // 周期の違う文字列をつなげる
            while ((int)s.size() < 30) {
                string u = random_string(rnd(1, 5), rnd(1, 3));
                int len = rnd(1, 15);
                for (int i = 0; i < len; i++) s += u[i % u.size()];
            }
        } else {
            // 2 倍にする操作を繰り返す
            s = random_string(rnd(1, 3), 2);
            while ((int)s.size() < 20) {
                s += s;
                if (rnd(0, 1)) s += random_string(1, 2);
            }
        }
        printf("%d %s\n", (int)s.size(), s.c_str());
    }
}
