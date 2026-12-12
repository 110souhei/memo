#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);
#include "../../DataStructure/double-ended-priority-queue.hpp"

// interval heap の条件: 組の中は最小 <= 最大で、親の組の区間に含まれる
template <typename Q>
bool valid(const Q& q) {
    int n = q.d.size();
    rep(i, n) {
        if ((i & 1) && q.comp(q.d[i], q.d[i - 1])) return false;
        if (i < 2) continue;
        int p = (i / 2 - 1) / 2 * 2;
        if (q.comp(q.d[i], q.d[p]) || q.comp(q.d[p + 1], q.d[i])) return false;
    }
    return true;
}

// enc: 入力の整数 -> 要素、dec: 要素 -> 整数
template <typename T, typename C, typename Enc, typename Dec>
void solve(int n, int q, C comp, Enc enc, Dec dec) {
    vector<T> v;
    rep(i, n) {
        int x;
        cin >> x;
        v.push_back(enc(x));
    }
    DoubleEndedPriorityQueue<T, C> que(comp);
    if (n % 3 == 1) {
        for (auto& x : v) que.push(x);
    } else {
        que = DoubleEndedPriorityQueue(v, comp);
    }
    auto state = [&]() {
        if (!valid(que)) puts("BAD heap");
        printf("%d %d", que.size(), (int)que.empty());
        if (!que.empty()) printf(" %d %d", dec(que.min()), dec(que.max()));
        puts("");
    };
    multiset<T> rest(v.begin(), v.end());  // 要素そのものが過不足なく出てくるかを確かめる
    auto out = [&](const T& x) {
        auto it = rest.find(x);
        if (it == rest.end()) puts("BAD element");
        else rest.erase(it);
        printf("%d\n", dec(x));
    };
    state();
    rep(i, q) {
        int t;
        cin >> t;
        if (t == 0) {
            int x;
            cin >> x;
            T y = enc(x);
            rest.insert(y);
            que.push(y);
        } else {
            out(t == 1 ? que.pop_min() : que.pop_max());
        }
        state();
    }
    while (!que.empty()) out(que.size() % 3 ? que.pop_min() : que.pop_max());
    if (!rest.empty()) puts("BAD rest");
}

int main() {
    int T;
    cin >> T;
    while (T--) {
        int mode, n, q;
        cin >> mode >> n >> q;
        auto id = [](int x) { return x; };
        if (mode == 0) solve<int>(n, q, less<int>(), id, id);
        if (mode == 1) solve<int>(n, q, greater<int>(), id, id);
        if (mode == 2) {
            auto enc = [](int x) { return string(20, 'a') + to_string(2000000000LL + x); };
            auto dec = [](const string& s) { return s.empty() ? inf : (int)(stoll(s.substr(20)) - 2000000000LL); };
            solve<string>(n, q, less<string>(), enc, dec);
        }
        if (mode == 3) {
            int cnt = 0;
            solve<P>(n, q, [](const P& a, const P& b) { return a.first < b.first; },
                     [&](int x) { return P(x, cnt++); }, [](const P& p) { return p.first; });
        }
    }
}
