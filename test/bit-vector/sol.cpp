#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i= 0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../DataStructure/bit-vector.hpp"

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if(!(cin>>T)) return 0;
    while(T--){
        int n,q;
        cin>>n>>q;
        int k;
        cin>>k;
        BitVector<int> bv(n);
        for(int i=0;i<k;i++){
            int pos; cin>>pos;
            bv.set(pos);
        }
        bv.build();
        for(int i=0;i<q;i++){
            char type; cin>>type;
            if(type=='G'){
                int pos; cin>>pos;
                cout<<(bv.get(pos)?1:0)<<"\n";
            }else if(type=='R'){
                char sub; cin>>sub;
                if(sub=='1'){
                    int r; cin>>r;
                    cout<<bv.rank1(r)<<"\n";
                }else{ // '0'
                    int r; cin>>r;
                    cout<<bv.rank0(r)<<"\n";
                }
            }else if(type=='S'){
                char sub; cin>>sub;
                if(sub=='1'){
                    int kk; cin>>kk;
                    cout<<bv.select1(kk)<<"\n";
                }else{ // '0'
                    int kk; cin>>kk;
                    cout<<bv.select0(kk)<<"\n";
                }
            }
        }
    }
    return 0;
}
