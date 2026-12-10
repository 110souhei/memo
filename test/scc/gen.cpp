// SCC のテスト入力を作る。
// 使い方: gen <seed> [large]
//   出力: N M のあと M 行の有向辺 a b (0-indexed)。自己ループ・多重辺あり。
//   large を付けると N = 5*10^5 程度の大きいケース (深い DFS になる形を含む) を出す。
#include <bits/stdc++.h>
using namespace std;

mt19937_64 rng;
int rnd(int l, int r) { return uniform_int_distribution<int>(l, r)(rng); }  // [l, r]

// 頂点をいくつかのグループに分け、グループ内は閉路、グループ間はランダムな順序で前向きの辺を張る。
// extra 本だけ完全ランダムな辺を足す (グループがくっつくことがある)。
void planted(int n, int groups, long long forward, long long inner, long long extra, vector<pair<int, int>>& es) {
    vector<int> perm(n);
    iota(perm.begin(), perm.end(), 0);
    shuffle(perm.begin(), perm.end(), rng);
    vector<int> cut;
    for(int i = 0; i < groups - 1; i++) cut.push_back(rnd(1, max(1, n - 1)));
    cut.push_back(0);
    cut.push_back(n);
    sort(cut.begin(), cut.end());
    cut.erase(unique(cut.begin(), cut.end()), cut.end());
    int g = cut.size() - 1;
    vector<int> gid(n);
    for(int k = 0; k < g; k++){
        for(int i = cut[k]; i < cut[k + 1]; i++) gid[perm[i]] = k;
        int sz = cut[k + 1] - cut[k];
        if(sz >= 2 || rnd(0, 1)){
            for(int i = cut[k]; i < cut[k + 1]; i++){
                int j = (i + 1 < cut[k + 1]) ? i + 1 : cut[k];
                es.push_back({perm[i], perm[j]});
            }
        }
    }
    for(long long t = 0; t < inner; t++){
        int k = rnd(0, g - 1);
        es.push_back({perm[rnd(cut[k], cut[k + 1] - 1)], perm[rnd(cut[k], cut[k + 1] - 1)]});
    }
    for(long long t = 0; t < forward && g >= 2; t++){
        int a = rnd(0, g - 1), b = rnd(0, g - 1);
        if(a == b) continue;
        if(a > b) swap(a, b);
        es.push_back({perm[rnd(cut[a], cut[a + 1] - 1)], perm[rnd(cut[b], cut[b + 1] - 1)]});
    }
    for(long long t = 0; t < extra; t++) es.push_back({rnd(0, n - 1), rnd(0, n - 1)});
}

int main(int argc, char** argv) {
    unsigned long long seed = argc > 1 ? stoull(argv[1]) : 0;
    bool large = argc > 2 && string(argv[2]) == "large";
    rng.seed(seed * 1000003 + (large ? 7 : 0));
    int n;
    vector<pair<int, int>> es;
    if(!large){
        int type = seed % 4;
        if(type == 0){
            n = rnd(1, 8);
            int m = rnd(0, 2 * n + 2);
            for(int i = 0; i < m; i++) es.push_back({rnd(0, n - 1), rnd(0, n - 1)});
        }else if(type == 1){
            n = rnd(1, 60);
            int m = rnd(0, 3 * n);
            for(int i = 0; i < m; i++) es.push_back({rnd(0, n - 1), rnd(0, n - 1)});
        }else if(type == 2){
            n = rnd(1, 200);
            planted(n, rnd(1, n), rnd(0, 2 * n), rnd(0, n), rnd(0, 2), es);
        }else{
            // 疎なグラフ: 0 -> 1 -> ... の道 (ラベルはシャッフル) に後ろ向きの辺を少し足す
            n = rnd(1, 300);
            vector<int> perm(n);
            iota(perm.begin(), perm.end(), 0);
            shuffle(perm.begin(), perm.end(), rng);
            for(int i = 0; i + 1 < n; i++) if(rnd(0, 9)) es.push_back({perm[i], perm[i + 1]});
            int back = rnd(0, 5);
            for(int t = 0; t < back; t++){
                int a = rnd(0, n - 1), b = rnd(0, n - 1);
                if(a < b) swap(a, b);
                es.push_back({perm[a], perm[b]});
            }
        }
    }else{
        n = 500000;
        int type = seed % 5;
        if(type == 0){
            // 1 つの大きな閉路 (答えは 1 成分)
            vector<int> perm(n);
            iota(perm.begin(), perm.end(), 0);
            shuffle(perm.begin(), perm.end(), rng);
            for(int i = 0; i < n; i++) es.push_back({perm[i], perm[(i + 1) % n]});
        }else if(type == 1){
            // 0 -> 1 -> ... -> n-1 の長い道 (DFS の深さが n、答えは n 成分)
            for(int i = 0; i + 1 < n; i++) es.push_back({i, i + 1});
        }else if(type == 2){
            // 長い道に後ろ向きの辺をいくつか足す (深い DFS + 入れ子の閉路)
            for(int i = 0; i + 1 < n; i++) es.push_back({i, i + 1});
            for(int t = 0; t < 30; t++){
                int a = rnd(0, n - 1), b = rnd(0, n - 1);
                if(a < b) swap(a, b);
                es.push_back({a, b});
            }
        }else if(type == 3){
            for(int i = 0; i < n; i++) es.push_back({rnd(0, n - 1), rnd(0, n - 1)});
        }else{
            planted(n, rnd(1000, 100000), n / 2, n / 10, 3, es);
        }
    }
    shuffle(es.begin(), es.end(), rng);
    string out = to_string(n) + " " + to_string(es.size()) + "\n";
    for(auto [a, b] : es) out += to_string(a) + " " + to_string(b) + "\n";
    fwrite(out.data(), 1, out.size(), stdout);
}
