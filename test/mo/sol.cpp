#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../Misc/mo.hpp"

typedef unsigned long long ull;

// 各クエリで「区間の種類数」と「区間を左から読んだ列のハッシュ」を出す
// ハッシュは左右を区別する run (5 引数) で deque を持って計算し、種類数は 3 引数の run で求める
int main() {
    int n, q;
    cin >> n >> q;
    vector<int> a(n);
    for (auto& x : a) cin >> x;
    Mo mo(n);
    for (int i = 0; i < q; i++) {
        int l, r;
        cin >> l >> r;
        mo.add(l, r);
    }
    vector<int> cnt(100, 0), kinds(q);
    int cur = 0;
    mo.run([&](int i) { if (cnt[a[i]]++ == 0) cur++; },
           [&](int i) { if (--cnt[a[i]] == 0) cur--; },
           [&](int k) { kinds[k] = cur; });

    deque<int> dq;
    vector<ull> hs(q);
    bool bad = false;
    mo.run([&](int i) { dq.push_front(a[i]); },
           [&](int i) { dq.push_back(a[i]); },
           [&](int i) { if (dq.empty() || dq.front() != a[i]) bad = true; else dq.pop_front(); },
           [&](int i) { if (dq.empty() || dq.back() != a[i]) bad = true; else dq.pop_back(); },
           [&](int k) {
               ull h = 0;
               for (int x : dq) h = h * 1000003 + x + 1;
               hs[k] = h;
           });
    if (bad) puts("BAD erase");
    for (int i = 0; i < q; i++) printf("%d %llu\n", kinds[i], hs[i]);
}
