// 各 i で 1 文字ずつ比べる
#include <bits/stdc++.h>
using namespace std;

int main() {
    int T;
    cin >> T;
    while (T--) {
        string s;
        cin >> s;
        if (s == "-") s = "";
        int n = s.size();
        printf("%d:", n);
        for (int i = 0; i < n; i++) {
            int k = 0;
            while (i + k < n && s[k] == s[i + k]) k++;
            printf(" %d", k);
        }
        printf("\n");
    }
}
