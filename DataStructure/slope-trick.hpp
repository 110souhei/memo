template <typename T>
struct SlopeTrick {
    const T INF = numeric_limits<T>::max() / 3;
    T min_f = 0, add_l = 0, add_r = 0;
    priority_queue<T> L;
    priority_queue<T, vector<T>, greater<T>> R;

    T get_min() const { return min_f; }

    // f が最小になる x の範囲 [l, r] (端がなければ -INF / INF)
    pair<T, T> argmin() const { return {top_L(), top_R()}; }

    // f(x) += a
    void add_all(T a) { min_f += a; }

    // f(x) += max(0, a - x)
    void add_a_minus_x(T a) {
        min_f += max(T(0), a - top_R());
        push_R(a);
        push_L(pop_R());
    }

    // f(x) += max(0, x - a)
    void add_x_minus_a(T a) {
        min_f += max(T(0), top_L() - a);
        push_L(a);
        push_R(pop_L());
    }

    // f(x) += |x - a|
    void add_abs(T a) {
        add_a_minus_x(a);
        add_x_minus_a(a);
    }

    // f(x) <- min_{y <= x} f(y)
    void clear_right() { R = decltype(R)(); }

    // f(x) <- min_{y >= x} f(y)
    void clear_left() { L = decltype(L)(); }

    // f(x) <- min_{x - b <= y <= x - a} f(y) (a <= b)
    void shift(T a, T b) { add_l += a, add_r += b; }

    // f(x) <- f(x - a)
    void shift(T a) { shift(a, a); }

    // f(x) の値。O(N log N)
    T get(T x) const {
        T res = min_f;
        auto l = L;
        for (; !l.empty(); l.pop()) res += max(T(0), l.top() + add_l - x);
        auto r = R;
        for (; !r.empty(); r.pop()) res += max(T(0), x - (r.top() + add_r));
        return res;
    }

private:
    void push_L(T a) { L.push(a - add_l); }
    T top_L() const { return L.empty() ? -INF : L.top() + add_l; }
    T pop_L() {
        T v = top_L();
        if (!L.empty()) L.pop();
        return v;
    }
    void push_R(T a) { R.push(a - add_r); }
    T top_R() const { return R.empty() ? INF : R.top() + add_r; }
    T pop_R() {
        T v = top_R();
        if (!R.empty()) R.pop();
        return v;
    }
};
