#include <bits/stdc++.h>
using namespace std;

// 三角形は頂点の 3 つ組の全探索。長さ 4 の閉路は頂点の 4 つ組の全探索で、多重度の積を足す
int main() {
    int T;
    scanf("%d", &T);
    while (T--) {
        int n, m;
        scanf("%d %d", &n, &m);
        vector<vector<long long>> c(n, vector<long long>(n));
        vector<pair<int, int>> es(m);
        for (auto& [a, b] : es) {
            scanf("%d %d", &a, &b);
            if (a != b) c[a][b]++, c[b][a]++;
        }
        vector<array<int, 3>> tri;
        for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) for (int k = j + 1; k < n; k++) {
            if (c[i][j] && c[j][k] && c[k][i]) tri.push_back({i, j, k});
        }
        printf("%d\n", (int)tri.size());
        for (auto& t : tri) printf("%d %d %d\n", t[0], t[1], t[2]);

        // i-j-k-l-i。1 つの閉路は始点 4 通り × 向き 2 通りで 8 回現れる
        long long total = 0;
        for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) for (int k = 0; k < n; k++) for (int l = 0; l < n; l++) {
            if (set<int>{i, j, k, l}.size() == 4) total += c[i][j] * c[j][k] * c[k][l] * c[l][i];
        }
        printf("%lld\n", total / 8);
        // 辺 {a, b} を 1 本決めて、残りの a-k-l-b の道を数える
        for (auto [a, b] : es) {
            long long s = 0;
            for (int k = 0; k < n; k++) for (int l = 0; l < n; l++) {
                if (a != b && set<int>{a, b, k, l}.size() == 4) s += c[a][k] * c[k][l] * c[l][b];
            }
            printf("%lld ", s);
        }
        puts("");
    }
}
