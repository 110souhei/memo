// 表をまるごと持つ素朴な O(NM) の DP で、LCS の長さと編集距離を出す
#include <bits/stdc++.h>
using namespace std;

int main() {
    int T;
    scanf("%d", &T);
    while (T--) {
        int n, m;
        scanf("%d %d", &n, &m);
        vector<int> a(n), b(m);
        for (auto& x : a) scanf("%d", &x);
        for (auto& x : b) scanf("%d", &x);
        vector<vector<int>> L(n + 1, vector<int>(m + 1, 0)), E(n + 1, vector<int>(m + 1, 0));
        for (int i = 0; i <= n; i++) E[i][0] = i;
        for (int j = 0; j <= m; j++) E[0][j] = j;
        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= m; j++) {
                if (a[i - 1] == b[j - 1]) L[i][j] = L[i - 1][j - 1] + 1;
                else L[i][j] = max(L[i - 1][j], L[i][j - 1]);
                E[i][j] = min({E[i - 1][j] + 1, E[i][j - 1] + 1, E[i - 1][j - 1] + (a[i - 1] != b[j - 1])});
            }
        }
        printf("%d %d\n", L[n][m], E[n][m]);
    }
}
