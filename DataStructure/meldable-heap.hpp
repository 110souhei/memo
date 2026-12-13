// 併合可能な最小ヒープ (leftist heap)。ヒープは根の番号で表し、-1 が空。全要素への加算は遅延で O(1)
template <class T, class Compare = less<T>>
struct MeldableHeap {
    struct Node {
        T val, lazy;
        int l, r, rank, sz;
    };
    vector<Node> nodes;
    Compare comp;

    int size(int h) const { return h == -1 ? 0 : nodes[h].sz; }
    T top(int h) const { return nodes[h].val; }

    int push(int h, T x) {
        nodes.push_back({x, T(), -1, -1, 1, 1});
        return meld(h, (int)nodes.size() - 1);
    }

    int pop(int h) {
        push_down(h);
        return meld(nodes[h].l, nodes[h].r);
    }

    void add(int h, T x) {
        if (h == -1) return;
        nodes[h].val += x;
        nodes[h].lazy += x;
    }

    // a と b を併合した根を返す (a と b はもう使わない)。右の枝をたどるので再帰は O(log N) 段
    int meld(int a, int b) {
        if (a == -1) return b;
        if (b == -1) return a;
        if (comp(nodes[b].val, nodes[a].val)) swap(a, b);
        push_down(a);
        int r = meld(nodes[a].r, b);
        Node& v = nodes[a];
        v.r = r;
        if (rank_of(v.l) < rank_of(v.r)) swap(v.l, v.r);
        v.rank = rank_of(v.r) + 1;
        v.sz = 1 + size(v.l) + size(v.r);
        return a;
    }

private:
    int rank_of(int h) const { return h == -1 ? 0 : nodes[h].rank; }

    void push_down(int h) {
        Node& v = nodes[h];
        if (v.lazy == T()) return;
        for (int c : {v.l, v.r}) {
            if (c == -1) continue;
            nodes[c].val += v.lazy;
            nodes[c].lazy += v.lazy;
        }
        v.lazy = T();
    }
};
