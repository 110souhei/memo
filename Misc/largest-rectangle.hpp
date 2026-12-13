// 最大長方形領域を求める関数を提供します

long long largest_rectangle(const vector<long long>& h) {
    long long max_area = 0;
    int n = static_cast<int>(h.size());
    vector<int> st;
    st.reserve(n + 1);
    st.push_back(-1);  // sentinel
    for (int i = 0; i < n; ++i) {
        while (st.back() != -1 && h[st.back()] > h[i]) {
            long long height = h[st.back()];
            st.pop_back();
            int width = i - st.back() - 1;
            max_area = max(max_area, height * width);
        }
        st.push_back(i);
    }
    while (st.size() > 1) {
        long long height = h[st.back()];
        st.pop_back();
        int width = n - st.back() - 1;
        max_area = max(max_area, height * width);
    }
    return max_area;
}

long long largest_rectangle_grid(const vector<string>& g) {
    if (g.empty() || g[0].empty()) return 0;
    const int H = static_cast<int>(g.size());
    const int W = static_cast<int>(g[0].size());
    vector<long long> heights(W, 0);
    long long best = 0;
    for (int i = 0; i < H; ++i) {
        for (int j = 0; j < W; ++j) {
            if (g[i][j] == '.') {
                ++heights[j];
            } else {
                heights[j] = 0;
            }
        }
        best = max(best, largest_rectangle(heights));
    }
    return best;
}
