// Math/lu-decomposition.hpp: LU分解と線形連立方程式・逆行列計算

struct LU {
    // 行列サイズ
    int n;
    // ひとつの行列に L(対角は0)、Uを格納
    // mat[i][j] (i>j) は L[i][j] (乗数), mat[i][j] (i<=j) は U[i][j]
    vector<vector<double>> mat;
    // 置換ベクトル: piv[i] = 元の行番号が現在行 i の位置にある
    vector<int> piv;
    // 計算結果
    double lad_;
    bool singular_flag;
    int det_sign_parity; // 行列の符号（±1）を保持

private:
    constexpr static double EPS = 1e-12;

public:
    // コンストラクタ: a のコピーを取り LU 分解
    explicit LU(const vector<vector<double>>& a) : n((int)a.size()) {
        mat = a;                     // コピー
        piv.resize(n);
        for (int i = 0; i < n; ++i) piv[i] = i;
        lad_ = 0.0;
        det_sign_parity = 1;
        singular_flag = false;

        for (int k = 0; k < n && !singular_flag; ++k) {
            // 部分行列から最大絶対値を持つ行を探索
            int max_row = k;
            for (int i = k + 1; i < n; ++i)
                if (std::abs(mat[i][k]) > std::abs(mat[max_row][k]))
                    max_row = i;

            if (std::abs(mat[max_row][k]) < EPS) {
                singular_flag = true;
                break;
            }

            // 行を入れ替える
            if (max_row != k) {
                swap(mat[k], mat[max_row]);
                det_sign_parity *= -1;
                swap(piv[k], piv[max_row]);
            }

            double pivot = mat[k][k];
            lad_ += std::log(std::abs(pivot));
            det_sign_parity *= (pivot >= 0.0) ? 1 : -1;

            for (int i = k + 1; i < n; ++i) {
                mat[i][k] /= pivot;
                for (int j = k + 1; j < n; ++j)
                    mat[i][j] -= mat[i][k] * mat[k][j];
            }
        }
    }

    // 行列が特異か
    bool singular() const { return singular_flag; }

    // 行列式の符号（特異なら 0）
    int det_sign() const { return singular_flag ? 0 : det_sign_parity; }

    // |行列式| の自然対数
    double log_abs_det() const { return lad_; }

    // 線形連立方程式 Ax = b の解ベクトルを返す
    vector<double> solve(const vector<double>& b) const {
        vector<double> y(n), x(n);
        for (int i = 0; i < n; ++i) y[i] = b[piv[i]];  // 置換済み b

        // 前進代入 (L は単位対角)
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < i; ++j)
                y[i] -= mat[i][j] * y[j];
        }

        // 後退代入 (U の対角)
        for (int i = n - 1; i >= 0; --i) {
            double sum = y[i];
            for (int j = i + 1; j < n; ++j)
                sum -= mat[i][j] * x[j];
            x[i] = sum / mat[i][i];
        }
        return x;
    }

    // 逆行列を返す (非特異なときのみ意味がある)
    vector<vector<double>> inverse() const {
        vector<vector<double>> inv(n, vector<double>(n, 0.0));
        for (int col = 0; col < n; ++col) {
            vector<double> e(n, 0.0);
            e[col] = 1.0;
            vector<double> colsol = solve(e);
            for (int row = 0; row < n; ++row)
                inv[row][col] = colsol[row];
        }
        return inv;
    }
};
