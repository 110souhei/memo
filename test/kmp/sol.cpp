#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../String/kmp.hpp"

// text の prefix_function と、pattern の出現位置
int main() {
    int T;
    cin >> T;
    while (T--) {
        string t, p;
        cin >> t >> p;
        if (t == "-") t = "";
        for (int x : prefix_function(t)) printf("%d ", x);
        printf("|");
        for (int x : find_all(t, p)) printf(" %d", x);
        printf("\n");
    }
}
