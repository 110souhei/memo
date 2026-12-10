#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../Math/berlekamp-massey.hpp"

// テスト用の最小限の素体
template <int Q>
struct Fp {
    int v;
    Fp(ll x = 0) : v((int)((x % Q + Q) % Q)) {}
    Fp& operator+=(Fp o) { v = (v + o.v) % Q; return *this; }
    Fp& operator-=(Fp o) { v = (v - o.v + Q) % Q; return *this; }
    Fp& operator*=(Fp o) { v = (int)((ll)v * o.v % Q); return *this; }
    Fp& operator/=(Fp o) { return *this *= o.inv(); }
    Fp operator-() const { return Fp(-v); }
    friend Fp operator+(Fp a, Fp b) { return a += b; }
    friend Fp operator-(Fp a, Fp b) { return a -= b; }
    friend Fp operator*(Fp a, Fp b) { return a *= b; }
    friend Fp operator/(Fp a, Fp b) { return a /= b; }
    bool operator==(Fp o) const { return v == o.v; }
    Fp inv() const { Fp r = 1, b = *this; for (int e = Q - 2; e; e >>= 1, b *= b) if (e & 1) r *= b; return r; }
};

// 出力: 最短の漸化式の長さ L (係数が本当に漸化式になっているかを確かめる) / 第 N 項
int main() {
    int T;
    cin >> T;
    while (T--) {
        int n;
        cin >> n;
        vector<Fp<3>> a(n);
        for (auto& x : a) { int v; cin >> v; x = v; }
        auto c = berlekamp_massey(a);
        int L = c.size();
        for (int i = L; i < n; i++) {
            Fp<3> s = 0;
            for (int j = 1; j <= L; j++) s += c[j - 1] * a[i - j];
            if (!(s == a[i])) puts("BAD recurrence");
        }
        printf("%d\n", L);

        using F = Fp<998244353>;
        int L2, N;
        cin >> L2 >> N;
        vector<F> c2(L2), a2(L2);
        for (auto& x : c2) { ll v; cin >> v; x = v; }
        for (auto& x : a2) { ll v; cin >> v; x = v; }
        printf("%d\n", linear_recurrence_nth(a2, c2, N).v);
        // 漸化式の数列から berlekamp_massey で係数を戻せるか (長さ 2L あれば一意)
        vector<F> seq(2 * L2 + 2);
        rep(i, (int)seq.size()) seq[i] = linear_recurrence_nth(a2, c2, i);
        auto back = berlekamp_massey(seq);
        rep(i, (int)seq.size()) if (!(linear_recurrence_nth(seq, back, i + 40) == linear_recurrence_nth(a2, c2, i + 40))) { puts("BAD restore"); break; }
    }
}
