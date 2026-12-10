template <typename T>
vector<int> bipartite_coloring(const Graph<T>& g) {
    int n = g.g.size();
    vector<int> c(n, -1);
    for (int s = 0; s < n; s++) {
        if (c[s] >= 0) continue;
        c[s] = 0;
        vector<int> st = {s};
        while (!st.empty()) {
            int v = st.back();
            st.pop_back();
            for (auto& e : g.g[v]) {
                if (c[e.to] < 0) {
                    c[e.to] = c[v] ^ 1;
                    st.push_back(e.to);
                } else if (c[e.to] == c[v]) {
                    return {};
                }
            }
        }
    }
    return c;
}
