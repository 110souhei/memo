// ずーーーに簡単な全探索。全頂点・全クエリをたらっぷり調べて、定義通りの接点を探す
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using pii = pair<ll,ll>;
using i128 = __int128_t;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T; 
    if(!(cin >> T)) return 0;
    for(int tc=0; tc<T; ++tc){
        int N,Q;
        cin >> N >> Q;
        vector<pii> P(N);
        for(int i=0;i<N;i++) cin >> P[i].first >> P[i].second;
        vector<pii> Qs(Q);
        for(int i=0;i<Q;i++) cin >> Qs[i].first >> Qs[i].second;
        for(int qi=0; qi<Q; ++qi){
            ll qx = Qs[qi].first;
            ll qy = Qs[qi].second;
            vector<int> lefts, rights;
            for(int i=0;i<N;i++){
                bool left_ok=true, right_ok=true;
                ll ix = P[i].first, iy = P[i].second;
                ll vx = ix - qx;
                ll vy = iy - qy;
                for(int k=0;k<N;k++){
                    ll ox = P[k].first - qx;
                    ll oy = P[k].second - qy;
                    i128 cr = (i128)vx*oy - (i128)vy*ox;
                    if(cr < 0) left_ok=false;
                    if(cr > 0) right_ok=false;
                    if(!left_ok && !right_ok) break;
                }
                if(left_ok) lefts.push_back(i);
                if(right_ok) rights.push_back(i);
            }
            // choose nearest if multiple
            auto nearest = [&](const vector<int>& vec)->int{
                int best = vec[0];
                ll bestd = (P[best].first - qx)*(P[best].first - qx) +
                           (P[best].second - qy)*(P[best].second - qy);
                for(size_t t=1; t<vec.size(); ++t){
                    int id = vec[t];
                    ll d = (P[id].first - qx)*(P[id].first - qx) +
                           (P[id].second - qy)*(P[id].second - qy);
                    if(d < bestd){ bestd = d; best = id; }
                }
                return best;
            };
            int i = nearest(lefts);
            int j = nearest(rights);
            cout << i << ' ' << j << "\n";
        }
    }
    return 0;
}
