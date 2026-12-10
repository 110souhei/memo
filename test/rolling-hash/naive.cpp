// 文字列を直接比べる
#include <bits/stdc++.h>
using namespace std;

int main() {
    string s, t;
    int q;
    cin >> s >> t >> q;
    while (q--) {
        int l1, r1, l2, r2;
        cin >> l1 >> r1 >> l2 >> r2;
        string a = s.substr(l1, r1 - l1), b = t.substr(l2, r2 - l2);
        int k = 0;
        while (k < (int)a.size() && k < (int)b.size() && a[k] == b[k]) k++;
        printf("%d %d\n", (int)(a == b), k);
    }
}
