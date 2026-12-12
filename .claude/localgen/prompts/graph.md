- Graphs use this template. It is already included before the library: never redefine it.
```cpp
{{graph_template}}
```
  Libraries take a graph as `const Graph<T>& g` and read only `g.g[v]` (each element is an `Edge<T>` with `from`, `to`, `cost`, `idx`); the number of vertices is `(int)g.g.size()`. Tests build graphs with `Graph<int> g(n); g.add_edge(u, v);` (undirected; both directions share one idx) or `g.add_d_edge(u, v);` (directed).
