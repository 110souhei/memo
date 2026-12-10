#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../String/aho-corasick.hpp"

// 出現回数の合計とパターンごとの出現回数。next でたどった合計が count と一致するかも確かめる
int main() {
    int T;
    cin >> T;
    while (T--) {
        int k;
        cin >> k;
        AhoCorasick<3> ac;
        for (int i = 0; i < k; i++) {
            string p;
            cin >> p;
            ac.add(p);
        }
        string t;
        cin >> t;
        if (t == "-") t = "";
        ac.build();
        ll s = 0;
        for (int v = 0, i = 0; i < (int)t.size(); i++) v = ac.next(v, t[i]), s += ac.cnt[v];
        if (s != ac.count(t)) puts("BAD next");
        printf("%lld |", ac.count(t));
        for (ll c : ac.count_each(t)) printf(" %lld", c);
        printf("\n");
    }
}
