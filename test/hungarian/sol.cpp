#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../Graph/hungarian.hpp"

// 出力: 最小コスト
// 割当が有効 (列が範囲内で重複しない) か、コストが割当の和と一致するかを中で確かめ、だめなら BAD を出す。
// 値が小さいケースは T = int でも解いて同じ値になるか確かめる
template <typename T>
ll check(const vector<vector<T>>& a, int m) {
    int n = a.size();
    auto [cost, res] = hungarian(a);
    if ((int)res.size() != n) {
        puts("BAD size");
        return 0;
    }
    vector<bool> seen(m, false);
    T sum = 0;
    rep(i, n) {
        int j = res[i];
        if (j < 0 || j >= m || seen[j]) {
            puts("BAD assignment");
            return 0;
        }
        seen[j] = true;
        sum += a[i][j];
    }
    if (sum != cost) puts("BAD cost");
    return cost;
}

int main() {
    int T;
    cin >> T;
    while (T--) {
        int n, m;
        cin >> n >> m;
        vector<vector<ll>> a(n, vector<ll>(m));
        bool small = true;
        rep(i, n) rep(j, m) {
            cin >> a[i][j];
            if (abs(a[i][j]) > 100000000) small = false;
        }
        ll c = check(a, m);
        if (small) {
            vector<vector<int>> b(n, vector<int>(m));
            rep(i, n) rep(j, m) b[i][j] = a[i][j];
            if (check(b, m) != c) puts("BAD int");
        }
        printf("%lld\n", c);
    }
}
