#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../String/suffix-array.hpp"

// 接尾辞配列、LCP 配列、異なる部分文字列の個数
int main() {
    int T;
    cin >> T;
    while (T--) {
        string s;
        cin >> s;
        if (s == "-") s = "";
        auto sa = suffix_array(s);
        auto lcp = lcp_array(s, sa);
        ll n = s.size(), cnt = n * (n + 1) / 2;
        for (int x : lcp) cnt -= x;
        printf("%d:", (int)sa.size());
        for (int x : sa) printf(" %d", x);
        printf(" |");
        for (int x : lcp) printf(" %d", x);
        printf(" | %lld\n", cnt);
    }
}
