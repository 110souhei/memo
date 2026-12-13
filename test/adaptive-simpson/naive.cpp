// すべてのケースを直接積分して答えを出力する単純な実装
#include <bits/stdc++.h>
using namespace std;

long double integral_poly(const vector<long double>& coeffs, long double a, long double b){
    int deg = (int)coeffs.size() - 1;
    long double sum = 0.0L;
    for(int i=0;i<=deg;i++){
        int k = deg - i;               // degree of current term
        long double coeff = coeffs[i];
        long double pow_b = powl(b, k+1);
        long double pow_a = powl(a, k+1);
        sum += coeff * (pow_b - pow_a) / (k + 1);
    }
    return sum;
}

long double integral_sin(int k, long double a, long double b){
    long double ka = (long double)k * a;
    long double kb = (long double)k * b;
    return (-cosl(kb) + cosl(ka)) / (long double)k;
}

long double integral_cos(int k, long double a, long double b){
    long double ka = (long double)k * a;
    long double kb = (long double)k * b;
    return (sinl(kb) - sinl(ka)) / (long double)k;
}

long double integral_exp(int k, long double a, long double b){
    long double ka = (long double)k * a;
    long double kb = (long double)k * b;
    return (expl(kb) - expl(ka)) / (long double)k;
}

long double integral_rational(int k, long double a, long double b){
    long double sqrtk = sqrtl((long double)k);
    return (1.0L / sqrtk) * (atanl(sqrtk * b) - atanl(sqrtk * a));
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int T;
    if(!(cin >> T)) return 0;
    for(int t=0;t<T;t++){
        int type;
        cin >> type;
        long double a,b;
        long double ans;
        if(type==0){
            int deg;
            cin >> deg;
            vector<long double> coeffs(deg+1);
            for(int i=0;i<=deg;i++) cin >> coeffs[i];
            cin >> a >> b;
            ans = integral_poly(coeffs, a, b);
        }else if(type==1){
            int k; cin >> k;
            cin >> a >> b;
            ans = integral_sin(k, a, b);
        }else if(type==2){
            int k; cin >> k;
            cin >> a >> b;
            ans = integral_cos(k, a, b);
        }else if(type==3){
            int k; cin >> k;
            cin >> a >> b;
            ans = integral_exp(k, a, b);
        }else{ // type 4
            int k; cin >> k;
            cin >> a >> b;
            ans = integral_rational(k, a, b);
        }
        double out = (double)ans;
        printf("%.9f %.9f\n", out, out);
    }
    return 0;
}
