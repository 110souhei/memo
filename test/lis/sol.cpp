#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../Misc/lis.hpp"

// 狭義・広義それぞれで lis_ending と LIS の長さ。復元した添字列が条件を満たすかも確かめる
int main() {
    int T;
    cin >> T;
    while (T--) {
        int n;
        cin >> n;
        vector<int> a(n);
        for (auto& x : a) cin >> x;
        for (int strict = 1; strict >= 0; strict--) {
            auto e = lis_ending(a, strict);
            auto idx = lis(a, strict);
            for (int k = 0; k + 1 < (int)idx.size(); k++) {
                int i = idx[k], j = idx[k + 1];
                if (!(i < j && (strict ? a[i] < a[j] : a[i] <= a[j]))) puts("BAD lis");
            }
            for (int x : e) printf("%d ", x);
            printf("| %d\n", (int)idx.size());
        }
    }
}
