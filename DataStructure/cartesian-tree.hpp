template <typename T, typename Compare = less<T>>
struct CartesianTree {
    int root = -1;
    vector<int> par, left, right;  // 親・左の子・右の子 (いなければ -1)
    vector<int> L, R;              // 頂点 v の部分木は区間 [L[v], R[v]) で、a[v] がその区間の最小 (Compare の意味で)

    CartesianTree() = default;

    explicit CartesianTree(const vector<T>& a, Compare comp = Compare()) {
        int n = a.size();
        par.assign(n, -1), left.assign(n, -1), right.assign(n, -1);
        L.assign(n, 0), R.assign(n, n);
        // st: 根から右へたどる道 (下にいくほど値が大きい)
        vector<int> st;
        st.reserve(n);
        for (int i = 0; i < n; i++) {
            int last = -1;
            // 同じ値は取り出さないので、同じ値どうしは左にある方が祖先になる
            while (!st.empty() && comp(a[i], a[st.back()])) {
                last = st.back();
                R[last] = i;
                st.pop_back();
            }
            if (last != -1) {
                left[i] = last;
                par[last] = i;
            }
            if (!st.empty()) {
                par[i] = st.back();
                right[st.back()] = i;
                L[i] = st.back() + 1;
            }
            st.push_back(i);
        }
        if (n > 0) root = st[0];
    }
};
