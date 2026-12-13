// 使い方: gen <seed>
// 出力:
//   T                                (number of test cases)
//   ── before each case, an empty line
//   op a b [c d] [c]                 (depends on op)
//     op  が "+", "-", "*", "/" の いずれかの場合
//         a b : 第 1 分数 a/b
//         c d : 第 2 分数 c/d
//     op が "cmp" の場合
//         a b c d : 2 つの分数 a/b と c/d
//     op が "floor" / "ceil" の場合
//         a b : 分数 a/b
//     op が "mix" の場合
//         a b c : 分数 a/b と整数 c
//
// 答え:
//   "+", "-", "*", "/"   : 1 行  "num den"  (約分後、den>0)
//   "cmp"                 : 1 行  "b0 b1 b2 b3 b4 b5"
//                            （==, !=, <, <=, >, >=）を 0/1 で出力
//   "floor" / "ceil"     : 1 行  整数  (floor or ceil の結果)
//   "mix"                 : 1 行  "num den"  ( (a/b)+c の約分後、den>0 )
// -----------------------------------------------

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    auto rnd = [&](ll lo, ll hi)->ll{
        return lo + (ll)(rng() % (hi - lo + 1));
    };

    auto randFrac = [&](bool extreme)->tuple<ll,ll> {
        ll n = extreme ? rnd(-1000000000LL, 1000000000LL) : rnd(-5,5);
        ll d;
        do { d = extreme ? rnd(-1000000000LL, 1000000000LL) : rnd(-5,5); } while(d==0);
        return {n,d};
    };

    int T = 30;
    printf("%d\n", T);
    while(T--){
        printf("\n");
        // choose operation
        int opIdx = rng() % 8; // 0:+ 1:- 2:* 3:/ 4:cmp 5:floor 6:ceil 7:mix
        char op;
        switch(opIdx){
            case 0: op = '+'; break;
            case 1: op = '-'; break;
            case 2: op = '*'; break;
            case 3: op = '/'; break;
            case 4: op = 'c'; break; // cmp indicator
            case 5: op = 'F'; break;
            case 6: op = 'C'; break;
            case 7: op = 'm'; break;
        }

        // decide whether to use extreme values for this case
        bool extreme = (rng() % 10 == 0);

        if(op=='+'||op=='-'||op=='*'||op=='/'){
            auto [a,b] = randFrac(extreme);
            ll c,d;
            do {
                tie(c,d) = randFrac(extreme);
            } while(op=='/' && c==0); // avoid division by zero
            printf("%c %lld %lld %lld %lld\n", op, a, b, c, d);
        }else if(op=='c'){ // cmp
            auto [a,b] = randFrac(extreme);
            ll c,d;
            do {
                tie(c,d) = randFrac(extreme);
            } while(false);
            printf("cmp %lld %lld %lld %lld\n", a, b, c, d);
        }else if(op=='F' || op=='C'){ // floor or ceil
            auto [a,b] = randFrac(extreme);
            printf("%c %lld %lld\n", op=='F'?'f':'c', a, b);
        }else{ // mix
            auto [a,b] = randFrac(extreme);
            ll c = extreme ? rnd(-1000000000LL, 1000000000LL) : rnd(-5,5);
            printf("mix %lld %lld %lld\n", a, b, c);
        }
        // Note: removed the erroneous double decrement of T.
    }
    return 0;
}
