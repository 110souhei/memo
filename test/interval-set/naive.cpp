// -10 から 59 の bool 配列で持つ
#include <bits/stdc++.h>
using namespace std;

int main() {
    int q;
    cin >> q;
    const int OFF = 10, N = 70;
    vector<bool> in(N, false);
    auto at = [&](int x) { return x + OFF >= 0 && x + OFF < N && in[x + OFF]; };
    while (q--) {
        int t, a, b;
        cin >> t >> a >> b;
        if (t == 0 || t == 1) {
            int c = 0;
            for (int x = a; x < b; x++) if (at(x) != (t == 0)) in[x + OFF] = (t == 0), c++;
            printf("%d", c);
        } else if (t == 2) {
            if (!at(a)) printf("N 0");
            else {
                int l = a, r = a;
                while (at(l - 1)) l--;
                while (at(r)) r++;
                printf("%d %d", l, r);
            }
        } else {
            int x = a;
            while (at(x)) x++;
            printf("%d", x);
        }
        int total = 0, cnt = 0;
        for (int x = -OFF; x < N - OFF; x++) {
            if (at(x)) total++;
            if (at(x) && !at(x - 1)) cnt++;
        }
        printf(" | %d %d\n", total, cnt);
    }
}
