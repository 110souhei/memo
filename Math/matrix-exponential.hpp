// 行列指数関数 expm をスケーリング並乗法で実装するヘルパ

// 1 乗法(行列積)   -----------------------------------------------
static vector<vector<double>> mat_mul(const vector<vector<double>>& a,
                                      const vector<vector<double>>& b) {
    int n = a.size();
    vector<vector<double>> c(n, vector<double>(n, 0.0));
    for (int i = 0; i < n; ++i) {
        for (int k = 0; k < n; ++k) {
            double aik = a[i][k];
            if (aik == 0.0) continue;
            for (int j = 0; j < n; ++j) {
                c[i][j] += aik * b[k][j];
            }
        }
    }
    return c;
}

// 2 加算   ------------------------------------------------------------
static vector<vector<double>> mat_add(const vector<vector<double>>& a,
                                      const vector<vector<double>>& b) {
    int n = a.size();
    vector<vector<double>> c(n, vector<double>(n));
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            c[i][j] = a[i][j] + b[i][j];
        }
    }
    return c;
}

// 3 スカラー倍   ------------------------------------------------------
static vector<vector<double>> mat_scale(const vector<vector<double>>& a,
                                        double s) {
    int n = a.size();
    vector<vector<double>> b(n, vector<double>(n));
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            b[i][j] = a[i][j] * s;
        }
    }
    return b;
}

// 4 単位行列   -------------------------------------------------------
static vector<vector<double>> mat_identity(int n) {
    vector<vector<double>> m(n, vector<double>(n, 0.0));
    for (int i = 0; i < n; ++i) m[i][i] = 1.0;
    return m;
}

// 5 1-ノルム   ---------------------------------------------------------
static double mat_norm1(const vector<vector<double>>& a) {
    int n = a.size();
    if (n == 0) return 0.0;
    double max_col = 0.0;
    for (int j = 0; j < n; ++j) {
        double sum = 0.0;
        for (int i = 0; i < n; ++i) sum += fabs(a[i][j]);
        if (sum > max_col) max_col = sum;
    }
    return max_col;
}

// 6 expm  -------------------------------------------------------------
vector<vector<double>> expm(const vector<vector<double>>& A) {
    int n = A.size();
    if (n == 0) return {};
    // スケーリング指数 s
    double normA = mat_norm1(A);
    int s = 0;
    if (normA > 0.5) {
        // log2(2*normA)
        s = (int)ceil(log2(normA * 2.0));
    }
    // B = A / 2^s
    double factor = ldexp(1.0, -s); // 1 / 2^s
    vector<vector<double>> B = mat_scale(A, factor);
    // Taylor series of exp(B)
    vector<vector<double>> term = mat_identity(n);   // B^0 / 0!
    vector<vector<double>> sum  = term;              // start with I
    double sum_norm = mat_norm1(sum);
    int k = 1;
    while (true) {
        // term = term * B / k
        term = mat_mul(term, B);
        term = mat_scale(term, 1.0 / k);
        sum = mat_add(sum, term);
        double term_norm = mat_norm1(term);
        sum_norm = mat_norm1(sum);
        if (term_norm < 1e-18 * sum_norm) break;
        ++k;
    }
    // Scaling back: square s times
    for (int i = 0; i < s; ++i) {
        sum = mat_mul(sum, sum);
    }
    return sum;
}
