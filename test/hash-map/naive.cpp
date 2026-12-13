// ブルートフォース実装：std::map でハッシュマップを再現します

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        int Q;
        cin >> Q;
        map<unsigned long long, long long> mp;
        while (Q--) {
            string op;
            cin >> op;
            if (op == "u") {                 // update/insert
                unsigned long long k; long long v;
                cin >> k >> v;
                mp[k] = v;
            } else if (op == "c") {          // contains
                unsigned long long k;
                cin >> k;
                cout << (mp.count(k) ? 1 : 0) << '\n';
            } else if (op == "r") {          // erase
                unsigned long long k;
                cin >> k;
                cout << (mp.erase(k) ? 1 : 0) << '\n';
            } else if (op == "sz") {         // size
                cout << mp.size() << '\n';
            } else if (op == "v") {          // value (operator[])
                unsigned long long k;
                cin >> k;
                cout << mp[k] << '\n';        // operator[] inserts default 0
            }
        }
    }
    return 0;
}
