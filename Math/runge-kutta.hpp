// 行列指数系統の数値積分: 固定ステップRK4, 自己適応式RK45

// 1 1次元演算   --------------------------------------------
static inline void vec_scale_add(vector<double> &v,
                                 const vector<double> &w,
                                 double alpha) {
    int n = v.size();
    for (int i = 0; i < n; ++i) v[i] += alpha * w[i];
}

// 2 RK4 -------------------------------------------------------
template<class F>
vector<double> rk4(F &&f,
                   double t0,
                   vector<double> y0,
                   double t1,
                   int steps) {
    int n = y0.size();
    vector<double> y = y0;
    double h = (t1 - t0) / steps;
    vector<double> k1(n), k2(n), k3(n), k4(n);
    vector<double> ytemp(n);

    for (int step = 0; step < steps; ++step) {
        double t = t0 + step * h;
        k1 = f(t, y);

        // k2
        for (int i = 0; i < n; ++i)
            ytemp[i] = y[i] + 0.5 * h * k1[i];
        k2 = f(t + 0.5 * h, ytemp);

        // k3
        for (int i = 0; i < n; ++i)
            ytemp[i] = y[i] + 0.5 * h * k2[i];
        k3 = f(t + 0.5 * h, ytemp);

        // k4
        for (int i = 0; i < n; ++i)
            ytemp[i] = y[i] + h * k3[i];
        k4 = f(t + h, ytemp);

        // update state
        for (int i = 0; i < n; ++i)
            y[i] += (h / 6.0) * (k1[i] + 2.0 * k2[i] + 2.0 * k3[i] + k4[i]);
    }
    return y;
}

// 3 Dormand–Prince RK45 ---------------------------------------
template<class F>
vector<double> rk45(F &&f,
                    double t0,
                    vector<double> y0,
                    double t1,
                    double tol = 1e-11) {
    int n = y0.size();
    vector<double> y = y0;
    double t = t0;
    double h = (t1 - t0) / 100.0; // 初期ステップ幅
    const double c[7] = {0.0, 1.0 / 5.0, 3.0 / 10.0, 4.0 / 5.0,
                         8.0 / 9.0, 1.0, 1.0};
    const double a[7][6] = {
        {}, // a[0] unused
        {1.0 / 5.0},
        {3.0 / 40.0, 9.0 / 40.0},
        {44.0 / 45.0, -56.0 / 15.0, 32.0 / 9.0},
        {19372.0 / 6561.0, -25360.0 / 2187.0,
         64448.0 / 6561.0, -212.0 / 729.0},
        {9017.0 / 3168.0, -355.0 / 33.0,
         46732.0 / 5247.0, 49.0 / 176.0, -5103.0 / 18656.0},
        {35.0 / 384.0, 0.0,
         500.0 / 1113.0, 125.0 / 192.0,
         -2187.0 / 6784.0, 11.0 / 84.0}
    };
    const double b[7]   = {35.0 / 384.0, 0.0, 500.0 / 1113.0,
                           125.0 / 192.0, -2187.0 / 6784.0,
                           11.0 / 84.0, 0.0};
    const double bstar[7] = {5179.0 / 57600.0, 0.0, 7571.0 / 16695.0,
                             393.0 / 640.0, -92097.0 / 339200.0,
                             187.0 / 2100.0, 1.0 / 40.0};

    vector<vector<double>> k(7, vector<double>(n, 0.0));

    while (t < t1 - 1e-12) {
        double h_adj = h;
        if (t + h_adj > t1) h_adj = t1 - t;

        // --- compute k1...k7
        k[0] = f(t, y);
        for (int i = 1; i <= 6; ++i) {
            vector<double> yi = y;
            for (int j = 0; j < i; ++j) {
                if (a[i][j] != 0.0)
                    vec_scale_add(yi, k[j], a[i][j] * h_adj);
            }
            k[i] = f(t + c[i] * h_adj, yi);
        }

        // --- compute 4th and 5th order increments
        vector<double> incr4(n, 0.0), incr5(n, 0.0);
        for (int i = 0; i <= 6; ++i) {
            if (b[i] != 0.0)
                vec_scale_add(incr4, k[i], b[i] * h_adj);
            if (bstar[i] != 0.0)
                vec_scale_add(incr5, k[i], bstar[i] * h_adj);
        }

        // --- error estimate
        double err = 0.0;
        for (int i = 0; i < n; ++i) {
            double delta = incr5[i] - incr4[i];
            double denom = tol * (1.0 + max(fabs(y[i]), fabs(incr5[i] + y[i])));
            double e = fabs(delta) / denom;
            if (e > err) err = e;
        }

        // --- step acceptance
        bool accept = (err <= 1.0);
        if (accept) {
            for (int i = 0; i < n; ++i)
                y[i] = incr5[i] + y[i];
            t += h_adj;
        }

        // --- next step size
        double factor;
        if (err == 0.0) {
            factor = 5.0;
        } else {
            factor = 0.9 * pow(err, -0.2); // err^(-1/5)
            if (factor > 5.0) factor = 5.0;
            if (factor < 0.2) factor = 0.2;
        }
        h = h_adj * factor;
        if (h < 1e-14) h = 1e-14; // safeguard
    }
    return y;
}
