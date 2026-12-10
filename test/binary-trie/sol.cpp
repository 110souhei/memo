#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../DataStructure/binary-trie.hpp"

int main() {
    int q;
    cin >> q;
    BinaryTrie<30> bt;
    while (q--) {
        int t;
        ll a, b;
        cin >> t >> a >> b;
        if (t == 0) bt.insert(a);
        else if (t == 1) {
            if (bt.count(a) > 0) bt.erase(a);
        } else if (t == 2) printf("%lld\n", bt.count(a));
        else if (t == 3) printf("%lld\n", bt.size() ? (ll)bt.min_xor(a) : -1LL);
        else if (t == 4) printf("%lld\n", bt.size() ? (ll)bt.max_xor(a) : -1LL);
        else if (t == 5) printf("%lld\n", a < bt.size() ? (ll)bt.kth(a, b) : -1LL);
        else printf("%lld\n", bt.count_less(a, b));
    }
}
