// Cholesky decomposition of a real symmetric n×n matrix
class Cholesky {
private:
    int n_;
    vector<vector<double>> L_;
    bool ok_;
public:
    // Decompose A, storing L s.t. A = L L^T
    explicit Cholesky(const vector<vector<double>>& a) : n_(a.size()), ok_(true) {
        L_.assign(n_, vector<double>(n_, 0.0));
        for (int i = 0; i < n_; i++) {
            for (int j = 0; j <= i; j++) {
                double sum = a[i][j];
                for (int k = 0; k < j; k++) {
                    sum -= L_[i][k] * L_[j][k];
                }
                if (i == j) {
                    if (sum <= 1e-9) {
                        ok_ = false;
                        return;
                    }
                    L_[i][j] = sqrt(sum);
                } else {
                    if (L_[j][j] <= 1e-9) {
                        ok_ = false;
                        return;
                    }
                    L_[i][j] = sum / L_[j][j];
                }
            }
        }
    }

    bool ok() const { return ok_; }

    vector<vector<double>> L() const { return L_; }

    // Solve A x = b using forward and back substitution
    vector<double> solve(const vector<double>& b) const {
        vector<double> y(n_);
        vector<double> x(n_);
        for (int i = 0; i < n_; i++) {
            double s = b[i];
            for (int k = 0; k < i; k++) s -= L_[i][k] * y[k];
            y[i] = (L_[i][i] > 1e-9) ? s / L_[i][i] : 0.0;
        }
        for (int i = n_ - 1; i >= 0; i--) {
            double s = y[i];
            for (int k = i + 1; k < n_; k++) s -= L_[k][i] * x[k];
            x[i] = (L_[i][i] > 1e-9) ? s / L_[i][i] : 0.0;
        }
        return x;
    }

    // 2 × sum of log L[i][i]
    double log_det() const {
        double sum = 0.0;
        for (int i = 0; i < n_; i++) {
            double d = L_[i][i];
            if (d <= 0) return -numeric_limits<double>::infinity();
            sum += log(d);
        }
        return 2.0 * sum;
    }
};
