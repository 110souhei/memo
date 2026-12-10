#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../String/manacher.hpp"

// 出力: 各 l について is_palindrome(l, r) (r = l..n) を 0/1 で 1 行 / odd(i) / even(i) / 最長の回文の長さ
int main() {
    string s;
    cin >> s;
    if (s == "-") s = "";
    int n = s.size();
    Manacher m(s);
    // vector<int> でも同じ結果になることを確かめる
    Manacher<vector<int>> mv(vector<int>(s.begin(), s.end()));
    for (int l = 0; l <= n; l++) {
        for (int r = l; r <= n; r++) {
            if (m.is_palindrome(l, r) != mv.is_palindrome(l, r)) { puts("vector mismatch"); return 0; }
            printf("%d", (int)m.is_palindrome(l, r));
        }
        printf("\n");
    }
    for (int i = 0; i < n; i++) printf("%d ", m.odd(i));
    printf("\n");
    for (int i = 1; i < n; i++) printf("%d ", m.even(i));
    printf("\n");
    auto [l, r] = m.longest();
    if (!m.is_palindrome(l, r)) puts("longest is not palindrome");
    printf("%d\n", r - l);
}
