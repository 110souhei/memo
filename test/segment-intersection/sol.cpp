#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../Geometry/segment-intersection.hpp"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        int N;
        cin >> N;
        vector<array<ll,4>> segs(N);
        for (int i = 0; i < N; i++) {
            cin >> segs[i][0] >> segs[i][1] >> segs[i][2] >> segs[i][3];
        }
        cout << (any_segments_intersect(segs) ? 1 : 0) << '\n';
    }
    return 0;
}
