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
