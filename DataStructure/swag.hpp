// 全体の集約を取れるキュー (Sliding Window Aggregation)。f は結合的ならよい (可換でなくてよい)、e は単位元
// push / pop / fold は償却 O(1)
template <typename T, typename F>
struct SWAG {
    F f;
    T e;
    vector<T> front_val, front_sum, back_val;   // front_sum[i]: front_val[i..] を前から順に結合したもの (末尾が先頭の要素)
    T back_sum;

    SWAG(F f, T e) : f(f), e(e), back_sum(e) {}

    int size() const { return front_val.size() + back_val.size(); }
    bool empty() const { return size() == 0; }

    void push(const T& x) {
        back_val.push_back(x);
        back_sum = f(back_sum, x);
    }

    // 先頭を取り除く
    void pop() {
        if (front_val.empty()) {
            // 後ろの山を逆順に前の山へ移す
            while (!back_val.empty()) {
                T x = back_val.back();
                back_val.pop_back();
                front_sum.push_back(front_sum.empty() ? x : f(x, front_sum.back()));
                front_val.push_back(x);
            }
            back_sum = e;
        }
        front_val.pop_back();
        front_sum.pop_back();
    }

    T front() const { return front_val.empty() ? back_val.front() : front_val.back(); }

    // 先頭から順に全部結合したもの (空なら e)
    T fold() const { return f(front_sum.empty() ? e : front_sum.back(), back_sum); }
};
