// 使い方: gen <seed> [big]
// 出力: T / 空行 / m n / m 行 n 列の実数(15桁有効桁), すべて空白区切り, 小行間は空行のみ
// 答え: 各ケースに対し:
//   1) 正確な奇異値(小数点以下 9 桁)を降順で出力 (n 個)
//   2) 1 か 0 を出力: 1 は U^T U = I, V^T V = I, U Σ V^T = A が 1e-6 以内に収まることを示す

#include <bits/stdc++.h>
using namespace std;

static constexpr double PI = acos(-1.0);

// Generate an orthogonal matrix of size sz via random Givens rotations
vector<vector<double>> random_orthogonal(int sz, mt19937_64& rng){
    vector<vector<double>> mat(sz, vector<double>(sz, 0.0));
    for(int i=0;i<sz;i++) mat[i][i]=1.0;
    int rotations = 2*sz + int(rng()%sz);
    uniform_int_distribution<int> uni(0,sz-1);
    uniform_real_distribution<double> ang(0.0,2*PI);
    for(int r=0;r<rotations;r++){
        int i=uni(rng), j=uni(rng);
        if(i==j) continue;
        if(i>j) swap(i,j);
        double theta = ang(rng);
        double c = cos(theta), s = sin(theta);
        for(int k=0;k<sz;k++){
            double a = mat[k][i];
            double b = mat[k][j];
            mat[k][i] = c*a - s*b;
            mat[k][j] = s*a + c*b;
        }
    }
    return mat;
}

// Compute A = P * diag(s) * Q^T
vector<vector<double>> build_matrix(int m, int n,
    const vector<double>& s,
    const vector<vector<double>>& P,
    const vector<vector<double>>& Q){
    vector<vector<double>> A(m, vector<double>(n,0.0));
    for(int r=0;r<m;r++){
        for(int c=0;c<n;c++){
            double val=0.0;
            for(int k=0;k<n;k++){
                val += P[r][k]*s[k]*Q[c][k];
            }
            A[r][c]=val;
        }
    }
    return A;
}

int main(int argc, char** argv){
    if(argc<2) return 0;
    mt19937_64 rng(atoll(argv[1]));
    bool big = (argc>=3 && string(argv[2])=="big");

    int T;
    vector<tuple<int,int,vector<vector<double>>>> cases;

    if(big){
        T=1;
        int m=150, n=150;
        vector<vector<double>> P = random_orthogonal(m,rng);
        vector<vector<double>> Q = random_orthogonal(n,rng);
        vector<double> s(n);
        uniform_real_distribution<double> us(0.5,10.0);
        for(int i=0;i<n;i++) s[i]=us(rng);
        auto A=build_matrix(m,n,s,P,Q);
        cases.emplace_back(m,n,move(A));
    }else{
        T=20 + rng()%31; // 20~50
        uniform_int_distribution<int> md(1,5); // m
        uniform_int_distribution<int> nd(1,5); // n
        for(int t=0;t<T;t++){
            int m=md(rng);
            int n=1+rng()%m; // 1..m
            vector<vector<double>> P = random_orthogonal(m,rng);
            vector<vector<double>> Q = random_orthogonal(n,rng);
            vector<double> s(n);
            for(int i=0;i<n;i++){
                double val = 0.75 + 0.5*i + rng()%1000/1000.0;
                if(val>10.0) val=10.0;
                s[i]=val;
            }
            auto A=build_matrix(m,n,s,P,Q);
            cases.emplace_back(m,n,move(A));
        }
    }

    printf("%d\n",T);
    for(auto& [m,n,A]: cases){
        printf("\n");
        printf("%d %d\n",m,n);
        cout.setf(ios::fixed);
        cout<<setprecision(15);
        for(int i=0;i<m;i++){
            for(int j=0;j<n;j++){
                if(j) cout<<" ";
                cout<<A[i][j];
            }
            cout<<"\n";
        }
    }
    return 0;
}
