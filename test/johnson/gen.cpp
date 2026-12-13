// 使い方: gen <seed> [big]
// 出力:
//   1 行目: T (20 ≦ T ≦ 50、big 指定時は 1)
//   それ以降、各ケースの先頭に空行（空白行）を 1 行出力
//   そのあと: n m  (0 ≦ n ≦ 8 (big は 2000), 0 ≦ m ≦ n*n (big は 10000))
//   m 行: u v w  (0 ≦ u,v < n, w は long long, 負値を含む)
//   ※ big 指定時は必ず 2000 10000 で、最初の 3 本行に負閉路を入れる。
// 生成されるグラフは有向で、自己ループ・多重辺を含めることがある。
// sol と naive は、各ケースについて次のフォーマットで出力する:
//   もし負閉路が存在すれば、1 行だけ "-1" を出力する。  
//   そうでなければ、距離行列を n 行出力する。各行に n 個の long long を空白で区切り、  
//   到達不可能なペアには INF = 4000000000000000000 を出力する。  
//   例: 
//     3 3
//     0 1 -2
//     1 2 1
//     2 0 -1
//   は 3 行に 9 個ずつの数を出力する（負閉路があるので "-1" を出力）。  
// すべての行は改行 ('\\n') で終わる。  
// 生成に使う重みは -5..5 から選び、偶数確率で極端な ±1E9 を入れる。  
// ここでは、負閉路を入れる確率や特殊形状（パス・スター・サイクル・完全グラフ・自己ループ・多重辺）を
// ランダムに混ぜて、ジョンソン法が正しく動くかを確認する。 

#include <bits/stdc++.h>
using namespace std;

// 乱数から重みを生成
long long random_weight(mt19937_64 &rng) {
    int r = rng() % 20;
    if (r == 0) {                 // 極端な大きい重み（±1e9）
        long long w = (rng() % 2 ? -1LL : 1LL) * ((rng() % 1000000000ULL) + 1);
        return w;
    }
    return (rng() % 11) - 5;       // -5 .. 5
}

// ランダム辺
vector<tuple<int,int,long long>> gen_random(int n,int m,mt19937_64 &rng){
    vector<tuple<int,int,long long>> e;
    for(int i=0;i<m;i++){
        int u=rng()%n,v=rng()%n;
        e.emplace_back(u,v,random_weight(rng));
    }
    return e;
}
vector<tuple<int,int,long long>> gen_path(int n,mt19937_64 &rng){
    vector<tuple<int,int,long long>> e;
    for(int i=0;i+1<n;i++) e.emplace_back(i,i+1,random_weight(rng));
    return e;
}
vector<tuple<int,int,long long>> gen_star(int n,mt19937_64 &rng){
    vector<tuple<int,int,long long>> e;
    int c=rng()%n;
    for(int v=0;v<n;v++) if(v!=c){
        e.emplace_back(c,v,random_weight(rng));
        e.emplace_back(v,c,random_weight(rng));
    }
    return e;
}
vector<tuple<int,int,long long>> gen_cycle(int n,mt19937_64 &rng){
    vector<tuple<int,int,long long>> e;
    for(int i=0;i<n;i++) e.emplace_back(i,(i+1)%n,random_weight(rng));
    return e;
}
vector<tuple<int,int,long long>> gen_complete(int n,mt19937_64 &rng){
    vector<tuple<int,int,long long>> e;
    for(int u=0;u<n;u++)
        for(int v=0;v<n;v++) if(u!=v) e.emplace_back(u,v,random_weight(rng));
    return e;
}
vector<tuple<int,int,long long>> gen_selfloop(int n,mt19937_64 &rng){
    vector<tuple<int,int,long long>> e;
    for(int i=0;i<n;i++) e.emplace_back(i,i,random_weight(rng));
    return e;
}
vector<tuple<int,int,long long>> gen_multi(int n,mt19937_64 &rng){
    vector<tuple<int,int,long long>> e;
    int u=rng()%n,v=rng()%n;
    for(int i=0;i<3;i++) e.emplace_back(u,v,random_weight(rng));
    return e;
}

int main(int argc,char**argv){
    mt19937_64 rng(atoll(argv[1]));
    bool big=(argc>2 && string(argv[2])=="big");

    if(big){
        int n=2000,m=10000;
        printf("1\n\n%d %d\n",n,m);
        // negative cycle 0->1->2->0
        printf("0 1 -1\n1 2 -1\n2 0 -1\n");
        for(int i=3;i<m;i++){
            int u=rng()%n,v=rng()%n;
            printf("%d %d %lld\n",u,v,random_weight(rng));
        }
        return 0;
    }

    int T=30; // 20 ≦ T ≦ 50
    printf("%d\n",T);
    while(T--){
        printf("\n");
        int n=1+rng()%8;
        if(rng()%15==0) n=1;
        int m=rng()%(n*n+1);
        if(n>1 && rng()%20==0) m=0;
        vector<tuple<int,int,long long>> edges;
        int shape=rng()%7;
        switch(shape){
            case 0: edges=gen_random(n,m,rng); break;
            case 1: edges=gen_path(n,rng); break;
            case 2: edges=gen_star(n,rng); break;
            case 3: edges=gen_cycle(n,rng); break;
            case 4: edges=gen_complete(n,rng); break;
            case 5: edges=gen_selfloop(n,rng); break;
            case 6: edges=gen_multi(n,rng); break;
        }
        // extra random edges
        for(int i=0;i<rng()%5;i++) edges.emplace_back(rng()%n,rng()%n,random_weight(rng));
        // add negative cycle with some probability
        if(rng()%6==0){
            if(n>=3){
                int a=rng()%n,b;do b=rng()%n;while(b==a);
                int c;do c=rng()%n;while(c==a||c==b);
                edges.emplace_back(a,b,-1);
                edges.emplace_back(b,c,-1);
                edges.emplace_back(c,a,-1);
            }else if(n==2){
                edges.emplace_back(0,1,-1);
                edges.emplace_back(1,0,-1);
            }else{
                edges.emplace_back(0,0,-5);
            }
        }
        if(rng()%8==0){int u=rng()%n;edges.emplace_back(u,u,-1);}
        if(!edges.empty() && rng()%12==0){
            auto e=edges[rng()%edges.size()];
            edges.push_back(e);
        }
        int final_m=edges.size();
        if(final_m>n*n) final_m=n*n;
        printf("%d %d\n",n,final_m);
        for(int i=0;i<final_m;i++){
            auto [u,v,w]=edges[i];
            printf("%d %d %lld\n",u,v,w);
        }
    }
    return 0;
}
