#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../DataStructure/cartesian-tree.hpp"

// 最小値が根の版と最大値が根の版について、root / par / left / right / L / R を出力する
template <typename CT>
void print(const CT& ct) {
    printf("%d\n", ct.root);
    for (auto* v : {&ct.par, &ct.left, &ct.right, &ct.L, &ct.R}) {
        for (int x : *v) printf("%d ", x);
        printf("\n");
    }
}

int main() {
    int n;
    cin >> n;
    vector<ll> a(n);
    for (auto& x : a) cin >> x;
    print(CartesianTree<ll>(a));
    print(CartesianTree<ll, greater<ll>>(a));
}
