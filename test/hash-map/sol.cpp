#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../DataStructure/hash-map.hpp"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if(!(cin >> T)) return 0;
    while (T--) {
        int Q;
        cin >> Q;
        HashMap<int> hm;
        string op;
        for (int i = 0; i < Q; ++i) {
            cin >> op;
            if (op[0] == 'u') {               // update
                unsigned long long k; int v;
                cin >> k >> v;
                hm[k] = v;
            } else if (op[0] == 'c') {        // contains
                unsigned long long k;
                cin >> k;
                cout << (hm.contains(k) ? 1 : 0) << '\n';
            } else if (op[0] == 'r') {        // erase
                unsigned long long k;
                cin >> k;
                cout << (hm.erase(k) ? 1 : 0) << '\n';
            } else if (op[0] == 's') {        // size
                cout << hm.size() << '\n';
            } else if (op[0] == 'v') {        // value
                unsigned long long k;
                cin >> k;
                cout << hm[k] << '\n';
            }
        }
    }
    return 0;
}
