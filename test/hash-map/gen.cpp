// 使い方: gen <seed> [big]
// 出力: <the input this program prints, line by line, with the meaning of every value>
// 答え: <exactly what sol.cpp and naive.cpp must print for each case or query, line by line, including which operation or quantity is computed>
#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    bool big = (argc > 2 && string(argv[2]) == "big");

    if (big) {
        // ONE BIG CASE: about 1e6 operations on 64‑bit keys.
        printf("1\n\n");
        const int Q = 1000000;
        printf("%d\n", Q);
        vector<unsigned long long> keys;
        keys.reserve(Q / 2);
        // 500k insert/update operations
        for (int i = 0; i < Q / 2; ++i) {
            unsigned long long k = rng();
            int v = 0;               // insert with value 0
            keys.push_back(k);
            printf("u %llu %d\n", k, v);
        }
        // 500k queries (contains or erase)
        for (int i = 0; i < Q / 2; ++i) {
            if (rng() % 2 == 0) {
                // contains query on a key that has been inserted
                unsigned long long k = keys[rng() % keys.size()];
                printf("c %llu\n", k);
            } else {
                // erase query on a random key
                unsigned long long k = rng();
                printf("r %llu\n", k);
            }
        }
        return 0;
    }

    // Small cases for thorough stress‑testing
    int T = 20 + (rng() % 31);          // 20 … 50 cases
    printf("%d\n", T);
    while (T--) {
        int Q = 10 + (rng() % 31);      // about 10 … 40 operations
        printf("\n");
        printf("%d\n", Q);

        unordered_set<unsigned long long> existing; // keys currently present
        for (int i = 0; i < Q; ++i) {
            int type = rng() % 5;       // 0: update, 1: contains, 2: erase, 3: size, 4: value
            switch (type) {
                case 0: { // update/insert
                    unsigned long long k;
                    bool duplicate = !existing.empty() && (rng() % 2 == 0);
                    if (duplicate) {
                        // pick an existing key to duplicate
                        auto it = existing.begin();
                        std::advance(it, rng() % existing.size());
                        k = *it;
                    } else {
                        k = rng();
                    }
                    int v = rng() % 101;   // 0 … 100
                    existing.insert(k);
                    printf("u %llu %d\n", k, v);
                    break;
                }
                case 1: { // contains
                    unsigned long long k;
                    bool hit = !existing.empty() && (rng() % 2 == 0);
                    if (hit) {
                        auto it = existing.begin();
                        std::advance(it, rng() % existing.size());
                        k = *it;
                    } else {
                        k = rng();
                    }
                    printf("c %llu\n", k);
                    break;
                }
                case 2: { // erase
                    unsigned long long k;
                    bool hit = !existing.empty() && (rng() % 2 == 0);
                    if (hit) {
                        auto it = existing.begin();
                        std::advance(it, rng() % existing.size());
                        k = *it;
                    } else {
                        k = rng();
                    }
                    printf("r %llu\n", k);
                    existing.erase(k); // erase if it exists
                    break;
                }
                case 3: { // size
                    printf("sz\n");
                    break;
                }
                case 4: { // value (operator[] with possible insertion)
                    unsigned long long k = rng();
                    printf("v %llu\n", k);
                    break;
                }
            }
        }
    }
    return 0;
}
