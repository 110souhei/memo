#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../DataStructure/slope-trick.hpp"

int main() {
    int q;
    cin >> q;
    SlopeTrick<ll> st;
    while (q--) {
        int t;
        ll a, b;
        cin >> t >> a >> b;
        if (t == 0) st.add_all(a);
        else if (t == 1) st.add_x_minus_a(a);
        else if (t == 2) st.add_a_minus_x(a);
        else if (t == 3) st.add_abs(a);
        else if (t == 4) st.clear_right();
        else if (t == 5) st.clear_left();
        else if (t == 6) st.shift(a, b);
        else if (t == 7) printf("%lld\n", st.get(a));
        else printf("%lld\n", st.get_min());
    }
}
