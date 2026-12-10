
template<typename Matrix, typename T>
void warshall_floyd(Matrix& g, T MAX_T){
    int n = g.size();
    for(int k = 0; k<n; k++){
        for(int i = 0; i<n; i++){
            for(int j = 0; j<n; j++){
                if(g[i][k] == MAX_T || g[k][j] == MAX_T)continue;
                g[i][j] = min(g[i][j],g[i][k] + g[k][j]);
            }
        }
    }
}

// warshall_floyd に渡す距離行列。対角は 0、辺がなければ MAX_T、多重辺は最小のコスト
template<typename T>
vector<vector<T>> adjacency_matrix(const Graph<T>& g, T MAX_T){
    int n = g.size();
    vector<vector<T>> d(n, vector<T>(n, MAX_T));
    for(int i = 0; i<n; i++){
        d[i][i] = 0;
        for(auto& e : g.g[i]) d[i][e.to] = min(d[i][e.to], e.cost);
    }
    return d;
}
