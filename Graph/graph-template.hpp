#pragma once
template<typename T = int>
struct Edge{
    int from,to;
    T cost;
    int idx;

    Edge() = default;

    Edge(int from, int to, T cost = -1, int idx = -1): from(from), to(to),cost(cost),idx(idx){}

    operator int() const {return to;} 
};


template <typename T = int>
struct Graph{
    vector<vector<Edge<T> > > g;
    int es = 0;

    Graph() = default;

    explicit Graph(int n) : g(n), es(0) {}

    int size() const { return g.size(); }

    vector<Edge<T> >& operator[](int v) { return g[v]; }
    const vector<Edge<T> >& operator[](int v) const { return g[v]; }

    void add_d_edge(int from, int to, T cost = 1){
        g[from].emplace_back(from,to,cost,es++);
    }

    void add_edge(int from, int to, T cost = 1){
        g[from].emplace_back(from,to,cost,es);
        g[to].emplace_back(to,from,cost,es++);
    }

    // 「u v」または「u v w」の行を m 本読む。padding = -1 なら 1-indexed の入力を 0-indexed にする
    void read(int m, int padding = -1, bool weighted = false, bool directed = false){
        for(int i = 0; i < m; i++){
            int a, b;
            cin >> a >> b;
            a += padding, b += padding;
            T c = 1;
            if(weighted) cin >> c;
            if(directed) add_d_edge(a, b, c);
            else add_edge(a, b, c);
        }
    }
};
