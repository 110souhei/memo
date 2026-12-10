/**
 * 【要確認】このライブラリで解けるか確かめて [x] を付ける (問題の選定は Claude の推測)
 * [ ] G - SCC: https://atcoder.jp/contests/practice2/tasks/practice2_g
 * [ ] H - Two SAT: https://atcoder.jp/contests/practice2/tasks/practice2_h
 * [ ] GRL_3_C Strongly Connected Components: https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=GRL_3_C
 * [ ] ABC245 F - Endless Walk: https://atcoder.jp/contests/abc245/tasks/abc245_f
 * [ ] ABC478 E - lt and le: https://atcoder.jp/contests/abc478/tasks/abc478_e
 *
 * @brief 強連結成分分解 (SCC)
 * 説明: 有向グラフ Graph<T> を強連結成分 (互いに行き来できる頂点の極大集合) に分解する。
 *   成分番号は成分のトポロジカル順に 0, 1, ..., size()-1 と振る。
 *   つまり辺 u -> v があれば comp[u] <= comp[v] (等号は u, v が同じ成分のとき)。
 *   自己ループ・多重辺があってもよい。add_edge (無向) で張った辺は両向きの有向辺として扱う。
 *   非再帰の Tarjan 法なので、N = 5*10^5 程度の深いグラフでもスタックで落ちない。
 *   使いどころ: 縮約して DAG にする (DP、到達可能性)、閉路の検出、2-SAT
 *     (x と ¬x が同じ成分なら充足不能、そうでなければ comp[x] > comp[¬x] のとき x を真にする)。
 *   縮約 DAG は comp と元の辺から作る: 辺 u -> v で comp[u] != comp[v] なら comp[u] -> comp[v]。
 * メンバ:
 *   comp[v]: 頂点 v (0-indexed) が属する成分の番号
 *   groups[k]: 成分 k に属する頂点の一覧 (昇順)
 * メソッド:
 *   StronglyConnectedComponents(g): g の頂点数 n = g.g.size() で分解する  O(N + M)
 *     (C++17 以降は StronglyConnectedComponents scc(g); で T を推論できる)
 *   size(): 成分の個数  O(1)
 *   operator[](v): comp[v]  O(1)
 *   same(u, v): u と v が同じ成分か  O(1)
 */
template <typename T = int>
struct StronglyConnectedComponents {
    vector<int> comp;
    vector<vector<int>> groups;

    StronglyConnectedComponents() = default;

    explicit StronglyConnectedComponents(const Graph<T>& g) { build(g); }

    void build(const Graph<T>& g) {
        int n = g.g.size();
        // ord: DFS の訪問順 (-1 は未訪問), low: lowlink, it: 次に見る辺の位置
        // st: Tarjan のスタック, cs: 再帰の代わりの DFS スタック
        vector<int> ord(n, -1), low(n), it(n, 0), st, cs;
        st.reserve(n);
        cs.reserve(n);
        comp.assign(n, -1);
        int now = 0, k = 0;
        for(int s = 0; s < n; s++){
            if(ord[s] != -1) continue;
            ord[s] = low[s] = now++;
            st.push_back(s);
            cs.push_back(s);
            while(!cs.empty()){
                int v = cs.back();
                if(it[v] < (int)g.g[v].size()){
                    int to = g.g[v][it[v]++].to;
                    if(ord[to] == -1){
                        ord[to] = low[to] = now++;
                        st.push_back(to);
                        cs.push_back(to);
                    }else if(comp[to] == -1){
                        // 訪問済みで成分が未確定 = to は st 上にある
                        low[v] = min(low[v], ord[to]);
                    }
                    continue;
                }
                cs.pop_back();
                if(!cs.empty()) low[cs.back()] = min(low[cs.back()], low[v]);
                if(low[v] == ord[v]){
                    while(true){
                        int u = st.back();
                        st.pop_back();
                        comp[u] = k;
                        if(u == v) break;
                    }
                    k++;
                }
            }
        }
        // Tarjan 法は行き先側 (シンク側) の成分から確定するので、番号を反転してトポロジカル順にする
        groups.assign(k, {});
        for(int v = 0; v < n; v++){
            comp[v] = k - 1 - comp[v];
            groups[comp[v]].push_back(v);
        }
    }

    int size() const { return groups.size(); }

    int operator[](int v) const { return comp[v]; }

    bool same(int u, int v) const { return comp[u] == comp[v]; }
};
