#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../Math/fraction.hpp"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if(!(cin >> T)) return 0;
    while(T--) {
        string op;
        cin >> op;
        if(op == "+" || op == "-" || op == "*" || op == "/") {
            ll a,b,c,d;
            cin >> a >> b >> c >> d;
            Fraction f1(a,b), f2(c,d);
            Fraction res;
            if(op == "+") res = f1 + f2;
            else if(op == "-") res = f1 - f2;
            else if(op == "*") res = f1 * f2;
            else res = f1 / f2;
            printf("%lld %lld\n", res.num, res.den);
        } else if(op == "cmp") {
            ll a,b,c,d;
            cin >> a >> b >> c >> d;
            Fraction f1(a,b), f2(c,d);
            bool eq = (f1 == f2);
            bool lt = (f1 < f2);
            bool gt = (f1 > f2);
            printf("%d %d %d %d %d %d\n",
                eq?1:0,
                eq?0:1,
                lt?1:0,
                (lt||eq)?1:0,
                gt?1:0,
                (gt||eq)?1:0
            );
        } else if(op == "f" || op == "c") {
            ll a,b;
            cin >> a >> b;
            Fraction f(a,b);
            ll ans = (op=="f") ? f.floor() : f.ceil();
            printf("%lld\n", ans);
        } else if(op == "mix") {
            ll a,b,c;
            cin >> a >> b >> c;
            Fraction f(a,b);
            Fraction res = f + Fraction(c,1);
            printf("%lld %lld\n", res.num, res.den);
        } else {
            // invalid operation, but not expected
            cerr << "Unknown operation: " << op << endl;
            return 1;
        }
    }
    return 0;
}
