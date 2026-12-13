#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../Geometry/polygon-union-area.hpp"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    for (int tc = 0; tc < T; ++tc) {
        int N;
        cin >> N;
        vector<vector<pair<long long,long long>>> polys;
        polys.reserve(N);
        for (int i = 0; i < N; ++i) {
            int V;
            cin >> V;
            vector<pair<long long,long long>> p;
            p.reserve(V);
            for (int j = 0; j < V; ++j) {
                long long x, y;
                cin >> x >> y;
                p.emplace_back(x, y);
            }
            polys.push_back(std::move(p));
        }
        double area = polygon_union_area(polys);
        cout << fixed << setprecision(9) << area << '\n';
    }
    return 0;
}
