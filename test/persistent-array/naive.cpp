// この brute force は、各バージョンで配列全体をコピーして永続配列を実装する。
// すべての操作を読み取り、set クエリではコピーして新しいバージョンを作成し、
// get クエリでは指定されたバージョンとインデックスから値を取り出して出力する。

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        int n, q;
        cin >> n >> q;
        vector<long long> init(n);
        for (int i = 0; i < n; ++i) cin >> init[i];
        vector<vector<long long>> ver;
        ver.reserve(q + 1);
        ver.push_back(init); // version 0
        
        for (int k = 0; k < q; ++k) {
            int type;
            cin >> type;
            if (type == 1) { // set
                int v, idx;
                long long x;
                cin >> v >> idx >> x;
                vector<long long> newVer = ver[v]; // copy entire array
                newVer[idx] = x;
                ver.push_back(move(newVer));
            } else { // get
                int v, idx;
                cin >> v >> idx;
                cout << ver[v][idx] << '\n';
            }
        }
    }
    return 0;
}
