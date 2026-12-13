// 1つの整数範囲内の素数を列挙する分割エラトステネス法
vector<long long> primes_in_range(long long L, long long R) {
    vector<long long> res;
    if (R <= 2) return res;                // Rが2以下なら素数は無い
    long long limit = static_cast<int>(sqrtl(R) + 1);  // sqrt(R)までの基礎素数を求める
    vector<char> mark(limit + 1, true);
    mark[0] = mark[1] = false;
    vector<int> base;
    for (int i = 2; i <= limit; ++i) {
        if (mark[i]) {
            base.push_back(i);
            if ((long long)i * i <= limit) {
                for (long long j = (long long)i * i; j <= limit; j += i)
                    mark[(int)j] = false;
            }
        }
    }

    long long segSize = R - L;
    vector<char> seg(segSize, true);
    for (int p : base) {
        long long pp = (long long)p * p;
        if (pp >= R) break;
        long long start = max(pp, ((L + p - 1) / p) * (long long)p);
        for (long long j = start; j < R; j += p)
            seg[(int)(j - L)] = false;
    }

    for (long long i = 0; i < segSize; ++i) {
        long long val = L + i;
        if (val >= 2 && seg[(int)i]) res.push_back(val);
    }
    return res;
}
