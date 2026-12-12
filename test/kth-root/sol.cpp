#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../Math/kth-root.hpp"

int main() {
    int T;
    scanf("%d", &T);
    while (T--) {
        unsigned long long a, k;
        scanf("%llu %llu", &a, &k);
        printf("%llu\n", kth_root_floor(a, k));
    }
}
