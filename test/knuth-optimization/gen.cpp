// 使い方: gen <seed> [big]
// 出力: T
//   (空行)
//   N
//   a[0] a[1] ... a[N-1]
// で、各ケースは空行で区切る。N は 0 以上 8 以下（big 時は 5000）
// 答え: 各ケースごとに、dp[0][N]（Merge Stones の最小合併コスト）を 1 行に 1 つずつ整数として出力する。  
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    auto rnd = [&](ll lo, ll hi) { return lo + (ll)(rng() % (hi - lo + 1)); };
    bool big = (argc >= 3 && string(argv[2]) == "big");
    if (big) {
        int T = 1;
        printf("%d\n", T);
        for (int tc = 0; tc < T; ++tc) {
            printf("\n");
            int N = 5000;
            printf("%d\n", N);
            for (int i = 0; i < N; ++i) {
                if (i) printf(" ");
                printf("%lld", 1000000000LL);
            }
            printf("\n");
        }
        return 0;
    }

    int T = 25; // fixed number of small test cases
    printf("%d\n", T);
    vector<vector<ll>> special_cases;
    // 0 elements
    special_cases.push_back({});
    // 1 element
    special_cases.push_back({5});
    // 3 zero elements
    special_cases.push_back({0,0,0});
    // 4 equal ones
    special_cases.push_back({1,1,1,1});
    // 8 all tens
    special_cases.push_back({10,10,10,10,10,10,10,10});
    // 8 random 0..10
    vector<ll> rnd8;
    for (int i = 0; i < 8; ++i) rnd8.push_back(rnd(0,10));
    special_cases.push_back(rnd8);
    // 7 random 0..10
    vector<ll> rnd7;
    for (int i = 0; i < 7; ++i) rnd7.push_back(rnd(0,10));
    special_cases.push_back(rnd7);
    // 5 decreasing
    vector<ll> dec5 = {10,9,8,7,6};
    special_cases.push_back(dec5);
    // 5 increasing
    vector<ll> inc5 = {0,1,2,3,4};
    special_cases.push_back(inc5);
    // 5 mix
    vector<ll> mix5 = {2,2,5,5,0};
    special_cases.push_back(mix5);
    // 4 random
    vector<ll> rnd4;
    for (int i = 0; i < 4; ++i) rnd4.push_back(rnd(0,10));
    special_cases.push_back(rnd4);
    // 6 random
    vector<ll> rnd6;
    for (int i = 0; i < 6; ++i) rnd6.push_back(rnd(0,10));
    special_cases.push_back(rnd6);

    // Fill remaining with random sizes 0..8
    while ((int)special_cases.size() < T) {
        int N = rnd(0,8);
        vector<ll> a(N);
        for (int i = 0; i < N; ++i) a[i] = rnd(0,10);
        special_cases.push_back(a);
    }

    for (int tc = 0; tc < T; ++tc) {
        printf("\n");
        auto &a = special_cases[tc];
        int N = (int)a.size();
        printf("%d\n", N);
        if (N > 0) {
            for (int i = 0; i < N; ++i) {
                if (i) printf(" ");
                printf("%lld", a[i]);
            }
            printf("\n");
        }
    }
    return 0;
}
