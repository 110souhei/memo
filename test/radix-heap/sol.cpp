#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../DataStructure/radix-heap.hpp"

int main() {
    int T;
    scanf("%d", &T);
    while (T--) {
        int q;
        scanf("%d", &q);
        RadixHeap<int> h;
        for (int i = 0; i < q; i++) {
            int t;
            scanf("%d", &t);
            if (t == 0) {
                unsigned long long x;
                scanf("%llu", &x);
                h.push(x, i);
            } else if (t == 1) {
                printf("%llu\n", h.pop().first);
            } else {
                printf("%d\n", (int)h.size());
            }
        }
    }
}
