// Graph/scc.hpp で強連結成分分解した結果を出す。
// 出力: 1 行目に成分数 K、2 行目に comp[0..N-1]、続く K 行に「成分 k の頂点数 頂点...」
#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../Graph/graph-template.hpp"
#include "../../Graph/scc.hpp"

int main() {
    int n, m;
    if(scanf("%d %d", &n, &m) != 2) return 1;
    Graph<int> g(n);
    vector<int> a(m), b(m);
    rep(i, m){
        if(scanf("%d %d", &a[i], &b[i]) != 2) return 1;
        g.add_d_edge(a[i], b[i]);
    }
    StronglyConnectedComponents scc(g);
    // operator[] と same が comp と食い違っていないか
    rep(i, m) assert(scc.same(a[i], b[i]) == (scc[a[i]] == scc[b[i]]));
    string out = to_string(scc.size()) + "\n";
    rep(v, n) out += to_string(scc[v]) + (v + 1 < n ? " " : "");
    out += "\n";
    for(auto& vs : scc.groups){
        out += to_string(vs.size());
        for(int v : vs) out += " " + to_string(v);
        out += "\n";
    }
    fwrite(out.data(), 1, out.size(), stdout);
}
