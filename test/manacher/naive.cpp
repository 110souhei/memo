#include <bits/stdc++.h>
using namespace std;

int main() {
    string s;
    cin >> s;
    if (s == "-") s = "";
    int n = s.size();
    auto pal = [&](int l, int r) {
        for (int i = l, j = r - 1; i < j; i++, j--) if (s[i] != s[j]) return false;
        return true;
    };
    int best = 0;
    for (int l = 0; l <= n; l++) {
        for (int r = l; r <= n; r++) {
            printf("%d", (int)pal(l, r));
            if (pal(l, r)) best = max(best, r - l);
        }
        printf("\n");
    }
    for (int i = 0; i < n; i++) {
        int k = 0;
        while (i - k - 1 >= 0 && i + k + 1 < n && s[i - k - 1] == s[i + k + 1]) k++;
        printf("%d ", 2 * k + 1);
    }
    printf("\n");
    for (int i = 1; i < n; i++) {
        int k = 0;
        while (i - k - 1 >= 0 && i + k < n && s[i - k - 1] == s[i + k]) k++;
        printf("%d ", 2 * k);
    }
    printf("\n");
    printf("%d\n", best);
}
