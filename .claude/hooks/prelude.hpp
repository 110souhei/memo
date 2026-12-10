// ライブラリ単体を構文チェックするときに先頭へ差し込む prelude。
// template/t.cpp と cpp.json の main スニペット相当。
#include <bits/stdc++.h>
#include <cassert>  // GCC 16 の bits/stdc++.h は <cassert> を含まない
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);
