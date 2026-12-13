// このプログラムは gen.cpp が生成する入力に対し、
// 読み取った整数、文字列 S、文字 C をそのまま
// 指定のフォーマットで出力する簡易実装（ブートストラップ版）です。
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    if (!(cin >> T)) return 0;
    for (int tc = 0; tc < T; ++tc) {
        long long N;
        cin >> N;
        // 0個の整数が存在する場合も空行はなくても cin は読み飛ばす
        for (long long i = 0; i < N; ++i) {
            long long v;
            cin >> v;
            if (i > 0) cout << ' ';
            cout << v;
        }
        string S;
        cin >> S;
        char C;
        cin >> C;
        cout << ' ' << S << ' ' << C << '\n';
    }
    return 0;
}
