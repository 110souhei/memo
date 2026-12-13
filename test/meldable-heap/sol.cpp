#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../DataStructure/meldable-heap.hpp"

int main() {
    int T;
    scanf("%d", &T);
    while (T--) {
        int K, q;
        scanf("%d %d", &K, &q);
        MeldableHeap<ll> hp;
        vector<int> root(K, -1);
        while (q--) {
            int t, h;
            scanf("%d %d", &t, &h);
            if (t == 0) {
                ll x;
                scanf("%lld", &x);
                root[h] = hp.push(root[h], x);
            } else if (t == 1) {
                printf("%lld\n", hp.top(root[h]));
                root[h] = hp.pop(root[h]);
            } else if (t == 2) {
                int b;
                scanf("%d", &b);
                root[h] = hp.meld(root[h], root[b]);
                root[b] = -1;
            } else if (t == 3) {
                ll x;
                scanf("%lld", &x);
                hp.add(root[h], x);
            } else {
                printf("%d\n", hp.size(root[h]));
            }
        }
    }
}
