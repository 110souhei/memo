// 乱数生成した各行列の実データを読み込み、正素成分を持つ単位 eigenvector
// で支配 eigenvalue（power_iteration）あるいは指定 mu に最も近い eigenvalue（inverse_iteration）
// を長倍精度 Jacobi の単純実装で求め、出力フォーマットは gen.cpp が指定する通りにします。
// すべてのサイズは 0〜8 以内で、計算量は小さいので単純枚挙で十分です。

#include <bits/stdc++.h>
using namespace std;
using ld = long double;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if(!(cin >> T)) return 0;
    for(int case_id=0; case_id<T; ++case_id){
        int op,n;
        ld mu=0.0;
        cin >> op >> n;
        if(op==2) cin >> mu;
        vector<vector<ld>> A(n, vector<ld>(n,0));
        for(int i=0;i<n;i++)
            for(int j=0;j<n;j++){
                double x;
                cin >> x;
                A[i][j]=x;
            }

        // ---------- Jacobi eigen‑decomposition ----------
        vector<vector<ld>> V(n, vector<ld>(n,0));
        if(n>0){
            for(int i=0;i<n;i++) V[i][i]=1;
            if(n>1){
                const ld eps = 1e-12L;      // tolerance for off–diagonal
                const int max_iter = 5*n*n;
                for(int iter=0; iter<max_iter; ++iter){
                    // find largest off‑diagonal element
                    int p=-1,q=-1;
                    ld maxoff=0;
                    for(int i=0;i<n;i++)
                        for(int j=i+1;j<n;j++)
                            if(fabsl(A[i][j])>maxoff){
                                maxoff=fabsl(A[i][j]); p=i; q=j;
                            }
                    if(maxoff<eps) break;  // converged

                    // compute rotation
                    ld app=A[p][p], aqq=A[q][q], apq=A[p][q];
                    ld tau = (aqq - app) / (2*apq);
                    ld t;
                    if(tau>=0) t = 1/(tau + sqrtl(tau*tau + 1));
                    else t = -1/(-tau + sqrtl(tau*tau + 1));
                    ld c = 1/sqrtl(t*t + 1);
                    ld s = t*c;

                    // apply rotation to A
                    for(int k=0;k<n;k++){
                        if(k!=p && k!=q){
                            ld aik = A[p][k];
                            ld akq = A[q][k];
                            A[p][k] = c*aik - s*akq;
                            A[k][p] = A[p][k];
                            A[q][k] = s*aik + c*akq;
                            A[k][q] = A[q][k];
                        }
                    }
                    ld app_new = c*c*app - 2*c*s*apq + s*s*aqq;
                    ld aqq_new = s*s*app + 2*c*s*apq + c*c*aqq;
                    A[p][p] = app_new;
                    A[q][q] = aqq_new;
                    A[p][q] = A[q][p] = 0;

                    // apply rotation to eigenvector matrix V
                    for(int k=0;k<n;k++){
                        ld vip = V[k][p];
                        ld viq = V[k][q];
                        V[k][p] = c*vip - s*viq;
                        V[k][q] = s*vip + c*viq;
                    }
                }
            }

            // after convergence, diagonal of A holds eigenvalues
        }

        vector<ld> eig(n);
        vector<vector<ld>> eigvec(n, vector<ld>(n));
        if(n>0){
            for(int i=0;i<n;i++) eig[i]=A[i][i];
            // V columns are eigenvectors
            for(int i=0;i<n;i++)
                for(int j=0;j<n;j++)
                    eigvec[i][j]=V[j][i]; // column i
            // normalize each eigenvector, adjust sign
            for(int i=0;i<n;i++){
                ld norm=0;
                for(int j=0;j<n;j++) norm+=eigvec[i][j]*eigvec[i][j];
                norm=sqrtl(norm);
                if(norm>0){
                    for(int j=0;j<n;j++) eigvec[i][j]/=norm;
                }
                // sign: largest absolute component positive
                int idx=0;
                for(int j=1;j<n;j++)
                    if(fabsl(eigvec[i][j])>fabsl(eigvec[i][idx])) idx=j;
                if(eigvec[i][idx]<0){
                    for(int j=0;j<n;j++) eigvec[i][j]=-eigvec[i][j];
                }
            }
        }

        // choose eigenpair
        int idx=0;
        if(n>0){
            if(op==1){
                ld best=0;
                for(int i=0;i<n;i++){
                    ld val=fabsl(eig[i]);
                    if(val>best){ best=val; idx=i;}
                }
            }else{
                ld best=1e300;
                for(int i=0;i<n;i++){
                    ld val=fabsl(eig[i]-mu);
                    if(val<best){ best=val; idx=i;}
                }
            }
        }

        // output
        cout.setf(ios::fixed); cout<<setprecision(9);
        if(n==0){
            cout << 0.0 << "\n";
        }else{
            cout << (double)eig[idx];
            for(int j=0;j<n;j++){
                cout << " " << (double)eigvec[idx][j];
            }
            cout << "\n";
        }
    }
    return 0;
}
