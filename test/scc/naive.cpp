// sol の出力を愚直に確かめるチェッカー。トポロジカル順は一意でないので、出力の diff ではなくこれで判定する。
// 使い方: naive <sol の出力ファイル> < 入力
//   正しければ OK を出して終了コード 0、間違っていれば NG: 理由 を出して終了コード 1。
// 確かめること:
//   - 出力の形 (comp[v] が [0, K)、groups[k] が空でなく昇順で comp と一致、全頂点がちょうど 1 回現れる)
//   - トポロジカル順: すべての辺 a -> b で comp[a] <= comp[b]
//   - 成分の分け方 (N <= 2000): 各頂点から BFS して到達可能性を求め、
//     「u と v が互いに到達可能」⇔「comp[u] == comp[v]」、u から v へ到達可能なら comp[u] <= comp[v]
//   - 成分の分け方 (N によらず): 各成分が成分内の辺だけで強連結であること。
//     辺の条件と合わせると、真の強連結成分と一致することが言える (大きいケース用)
#include <bits/stdc++.h>
using namespace std;

[[noreturn]] void ng(const string& msg) {
    printf("NG: %s\n", msg.c_str());
    exit(1);
}

int main(int argc, char** argv) {
    if(argc < 2){
        fprintf(stderr, "usage: naive <sol output> < input\n");
        return 2;
    }
    int n, m;
    if(scanf("%d %d", &n, &m) != 2) ng("input");
    vector<int> a(m), b(m);
    vector<vector<int>> g(n), rg(n);
    for(int i = 0; i < m; i++){
        if(scanf("%d %d", &a[i], &b[i]) != 2) ng("input");
        g[a[i]].push_back(b[i]);
        rg[b[i]].push_back(a[i]);
    }

    FILE* fp = fopen(argv[1], "r");
    if(!fp) ng("cannot open sol output");
    int k;
    if(fscanf(fp, "%d", &k) != 1) ng("missing K");
    if(k < 1 || k > n) ng("K out of range");
    vector<int> comp(n);
    for(int v = 0; v < n; v++){
        if(fscanf(fp, "%d", &comp[v]) != 1) ng("missing comp");
        if(comp[v] < 0 || comp[v] >= k) ng("comp out of range");
    }
    vector<vector<int>> groups(k);
    long long total = 0;
    for(int c = 0; c < k; c++){
        int sz;
        if(fscanf(fp, "%d", &sz) != 1) ng("missing group size");
        if(sz <= 0) ng("empty group");
        groups[c].resize(sz);
        for(int i = 0; i < sz; i++){
            if(fscanf(fp, "%d", &groups[c][i]) != 1) ng("missing group vertex");
            int v = groups[c][i];
            if(v < 0 || v >= n) ng("group vertex out of range");
            if(comp[v] != c) ng("groups and comp disagree");
            if(i > 0 && groups[c][i - 1] >= v) ng("group not strictly increasing");
        }
        total += sz;
    }
    int extra;
    if(fscanf(fp, "%d", &extra) == 1) ng("extra output");
    fclose(fp);
    if(total != n) ng("groups do not cover all vertices exactly once");

    // トポロジカル順の条件
    for(int i = 0; i < m; i++){
        if(comp[a[i]] > comp[b[i]]) ng("edge goes backward: " + to_string(a[i]) + " -> " + to_string(b[i]));
    }

    // 到達可能性から成分を求めて比べる (小さいケース)
    if(n <= 2000){
        vector<vector<char>> reach(n, vector<char>(n, 0));
        vector<int> q;
        for(int s = 0; s < n; s++){
            q.assign(1, s);
            reach[s][s] = 1;
            for(size_t h = 0; h < q.size(); h++){
                for(int to : g[q[h]]) if(!reach[s][to]){
                    reach[s][to] = 1;
                    q.push_back(to);
                }
            }
        }
        for(int u = 0; u < n; u++) for(int v = 0; v < n; v++){
            bool mutual = reach[u][v] && reach[v][u];
            if(mutual != (comp[u] == comp[v])) {
                ng("partition differs at " + to_string(u) + ", " + to_string(v));
            }
            if(reach[u][v] && comp[u] > comp[v]) ng("reachable pair goes backward");
        }
    }

    // 各成分が成分内の辺だけで強連結か (順向き・逆向きの両方で 1 頂点から全頂点に届くか)
    vector<int> seen(n, -1);
    for(int dir = 0; dir < 2; dir++){
        auto& h = dir == 0 ? g : rg;
        fill(seen.begin(), seen.end(), -1);
        for(int c = 0; c < k; c++){
            vector<int> q = {groups[c][0]};
            seen[groups[c][0]] = c;
            for(size_t i = 0; i < q.size(); i++){
                for(int to : h[q[i]]) if(comp[to] == c && seen[to] != c){
                    seen[to] = c;
                    q.push_back(to);
                }
            }
            if(q.size() != groups[c].size()) ng("component " + to_string(c) + " is not strongly connected");
        }
    }
    puts("OK");
}
