// 文字列 ('a'..'z') の多重集合を持つ trie。個数・接頭辞の個数・辞書順 k 番目
struct Trie {
    struct Node {
        array<int, 26> nx;
        int end = 0, cnt = 0;   // ここで終わる個数、ここを通る (部分木の) 個数
        Node() { nx.fill(-1); }
    };
    vector<Node> nodes = vector<Node>(1);

    int size() const { return nodes[0].cnt; }

    void insert(const string& s) {
        int v = 0;
        nodes[v].cnt++;
        for (char ch : s) {
            int c = ch - 'a';
            if (nodes[v].nx[c] == -1) {
                int u = nodes.size();
                nodes.emplace_back();
                nodes[v].nx[c] = u;
            }
            v = nodes[v].nx[c];
            nodes[v].cnt++;
        }
        nodes[v].end++;
    }

    // 1 個だけ消す。なければ false
    bool erase(const string& s) {
        int v = find(s);
        if (v == -1 || nodes[v].end == 0) return false;
        nodes[v].end--;
        v = 0;
        nodes[v].cnt--;
        for (char ch : s) {
            v = nodes[v].nx[ch - 'a'];
            nodes[v].cnt--;
        }
        return true;
    }

    int count(const string& s) const {
        int v = find(s);
        return v == -1 ? 0 : nodes[v].end;
    }

    int count_prefix(const string& p) const {
        int v = find(p);
        return v == -1 ? 0 : nodes[v].cnt;
    }

    // 辞書順で k 番目 (0-indexed、重複も数える)。k < size()
    string kth(int k) const {
        string res;
        int v = 0;
        while (k >= nodes[v].end) {
            k -= nodes[v].end;
            for (int c = 0; c < 26; c++) {
                int u = nodes[v].nx[c];
                if (u == -1) continue;
                if (k < nodes[u].cnt) {
                    res += char('a' + c);
                    v = u;
                    break;
                }
                k -= nodes[u].cnt;
            }
        }
        return res;
    }

private:
    int find(const string& s) const {
        int v = 0;
        for (char ch : s) {
            v = nodes[v].nx[ch - 'a'];
            if (v == -1) return -1;
        }
        return v;
    }
};
