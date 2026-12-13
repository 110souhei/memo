// 使い方: gen <seed>
// 出力: <the input this program prints, line by line, with the meaning of every value>
// 答え: <exactly what sol.cpp and naive.cpp must print for each case or query, line by line, including which operation or quantity is computed>
//
// 1.  形式
//     ───────────────────────────────────────────────────────
//     T  (テストケース数)
//     空行
//     op n [mu]           // op = 1 : power_iteration
//                          op = 2 : inverse_iteration
//                          [mu] は op = 2 のみ存在し、 double で表示される
//     A[0][0] A[0][1] … A[0][n-1]
//     A[1][0] …
//        ⋮
//     A[n-1][n-1]         // n=0 の場合、行列行は出力しない
//     空行
//     …                    // 以上を T 回繰り返す
//
//     行列 A は対称実数行列で、要素は 12 桁小数点後の固定小数形式（printf("%.12f")）で書く。
//     それ以外は空白で区切る。空の行で各ケースを区切っているので、cin >> で読み込めば OK である。<br>
//     <br>
// 2.  答え
//     ───────────────────────────────────────────────────────
//     sol.cpp と naive.cpp は各ケースごとに次を出力する（行列の読み込みは上記フォーマットに従う）:
//
//     λ v[0] v[1] … v[n-1]
//     // λ は実数、v は大きい絶対値を 1 として正規化された単位ベクトル（成分の符号は最大絶対値成分を正にしたもの）
//     // すべての成分は 9 桁小数で（printf("%.9f")）出力する。
//     // n = 0 の場合は λ のみを出力し、改行だけで終了する。<br>
//     <br>
//     例えば n=3 のケースでは:
//     3.141592653 0.707106781 0.707106781 0.000000000
//     <br>
//     これを sol.cpp （実装済みの Math/power-iteration.hpp を使う）と naive.cpp （Brute Force で実装）で計算し、比較する。<br>
//     すべてのケースで出力が一致すれば正しいと判定される。
//     <br>
// 3.  生成される内容
//     ───────────────────────────────────────────────────────
//     - n は 0 から 8 の範囲（小サイズ）で、0,1,... を含む。
//     - op には 1（power）と 2（inverse）が均等に配置される。op = 2 の場合は n が 1 以上である。
//     - power_iteration 用行列は対称実数行列 Q * diag(d) * Q^T で構成し、
//       d は [-10,10] で 0.5 以上離れた distinct な実数。最大絶対値を |d_max| とすると、
//       |d_max| は他の |d| から 0.5 以上離れている。
//     - inverse_iteration 用行列は同じ手順で生成し、
//       μ はランダムに選んだ d[i] に [-0.2, 0.2] のオフセットを足したもの（場合によっては 0 になる）
//       ただし μ が eigenvalue に極めて近い（|μ-d_i| < 1e-12）ときは「singular」ケースを確認できる。
//     - n = 0 のケースも 10% 程度で含める（power と inverse 両方）。
//
// 4.  使い方
//     ./gen 12345678 > input.txt
//
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main(int, char** argv){
    mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());
    if(argv[1]) rng.seed(atoll(argv[1]));
    uniform_int_distribution<int> dist_cases(20, 50);
    int T = dist_cases(rng);
    cout << T << "\n";
    uniform_int_distribution<int> dist_n(0, 8);
    uniform_int_distribution<int> dist_op(1, 2);
    uniform_real_distribution<double> dist_val(-10.0, 10.0);
    uniform_real_distribution<double> dist_off(-0.2, 0.2);
    for(int case_id=0; case_id<T; ++case_id){
        cout << "\n";
        int op = dist_op(rng);
        int n;
        if(op==1) n = dist_n(rng);
        else{ // inverse: ensure n>=1
            n = 0;
            while(n==0) n = dist_n(rng);
        }
        // Generate symmetric matrix of size n using Q * diag(d) * Q^T
        vector<vector<double>> A(n, vector<double>(n, 0.0));
        vector<double> d;
        if(n>0){
            // random orthogonal matrix via Gram-Schmidt
            vector<vector<double>> M(n, vector<double>(n));
            for(int i=0;i<n;i++) for(int j=0;j<n;j++) M[i][j] = dist_val(rng);
            vector<vector<double>> Q(n, vector<double>(n, 0.0)); // columns stored as rows
            for(int col=0; col<n; ++col){
                vector<double> v(n);
                for(int i=0;i<n;i++) v[i] = M[i][col];
                for(int j=0; j<col; ++j){
                    double proj = 0.0;
                    for(int i=0;i<n;i++) proj += v[i] * Q[j][i];
                    for(int i=0;i<n;i++) v[i] -= proj * Q[j][i];
                }
                double normv = 0.0;
                for(double x: v) normv += x*x;
                normv = sqrt(normv);
                if(normv<1e-12){ // redo this column
                    --col;
                    continue;
                }
                for(int i=0;i<n;i++) Q[col][i] = v[i]/normv;
            }
            // distinct eigenvalues d
            while((int)d.size()<n){
                double cand = dist_val(rng);
                bool ok=true;
                for(double x:d) if(fabs(x-cand)<=0.5){ok=false;break;}
                if(ok)d.push_back(cand);
            }
            // Build A = Q * diag(d) * Q^T
            for(int i=0;i<n;i++){
                for(int j=0;j<n;j++){
                    double s=0.0;
                    for(int k=0;k<n;k++) s += Q[k][i]*d[k]*Q[k][j];
                    A[i][j]=s;
                }
            }
        }
        if(op==1){
            cout << "1 " << n << "\n";
        }else{
            double mu = 0.0;
            if(n>0){
                uniform_int_distribution<int> dist_idx(0, n-1);
                int target = dist_idx(rng);
                mu = d[target] + dist_off(rng);
            }
            cout << "2 " << n << " " << setprecision(12) << fixed << mu << "\n";
        }
        if(n>0){
            for(int i=0;i<n;i++){
                for(int j=0;j<n;j++){
                    cout << setprecision(12) << fixed << A[i][j];
                    if(j+1<n) cout << " ";
                }
                cout << "\n";
            }
        }
    }
    return 0;
}
