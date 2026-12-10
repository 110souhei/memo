template <typename S>
struct Manacher {
    int n;
    // s の文字の間に区切りを入れた列 t (長さ 2n-1、t[2i] = s[i]) で、
    // 位置 c を中心とする最長の回文の半径 (中心を含む)。t[c-rad+1, c+rad-1] が回文
    vector<int> rad;

    explicit Manacher(const S& s) : n(s.size()) {
        if (n == 0) return;
        int m = 2 * n - 1;
        rad.assign(m, 0);
        // t の位置 a, b (偶奇は同じ) が一致するか。奇数の位置はどちらも区切りなので必ず一致する
        auto same = [&](int a, int b) { return (a & 1) || s[a / 2] == s[b / 2]; };
        for (int i = 0, j = 0; i < m;) {
            while (i - j >= 0 && i + j < m && same(i - j, i + j)) j++;
            rad[i] = j;
            int k = 1;
            while (i - k >= 0 && k + rad[i - k] < j) {
                rad[i + k] = rad[i - k];
                k++;
            }
            i += k;
            j -= k;
        }
    }

    // t の位置 c を中心とする最長の回文の、s での長さ
    int length(int c) const {
        int a = c - rad[c] + 1, b = c + rad[c] - 1;
        return b / 2 - (a + 1) / 2 + 1;
    }

    // s[l, r) が回文か (空文字列は回文とする)
    bool is_palindrome(int l, int r) const {
        if (l >= r) return true;
        return rad[l + r - 1] >= r - l;
    }

    // s[i] を中心とする最長の奇数長の回文の長さ
    int odd(int i) const { return length(2 * i); }

    // s[i-1] と s[i] の間を中心とする最長の偶数長の回文の長さ (1 <= i < n)
    int even(int i) const { return length(2 * i - 1); }

    // s の最長の回文部分文字列 [l, r)。同じ長さが複数あれば、中心がいちばん左のもの
    pair<int, int> longest() const {
        int best = 0, bl = 0;
        for (int c = 0; c < 2 * n - 1; c++) {
            int len = length(c);
            if (len > best) best = len, bl = (c + 1 - len) / 2;
        }
        return {bl, bl + best};
    }
};
