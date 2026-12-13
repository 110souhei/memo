#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../String/trie.hpp"

int main() {
    static char buf[1 << 20];
    int T;
    scanf("%d", &T);
    while (T--) {
        int q;
        scanf("%d", &q);
        Trie tr;
        while (q--) {
            int t;
            scanf("%d", &t);
            if (t == 4) {
                int k;
                scanf("%d", &k);
                printf("%s\n", tr.kth(k).c_str());
            } else if (t == 5) {
                printf("%d\n", tr.size());
            } else {
                scanf("%s", buf);
                string s = buf;
                if (t == 0) tr.insert(s);
                else if (t == 1) printf("%d\n", tr.erase(s) ? 1 : 0);
                else if (t == 2) printf("%d\n", tr.count(s));
                else printf("%d\n", tr.count_prefix(s));
            }
        }
    }
}
