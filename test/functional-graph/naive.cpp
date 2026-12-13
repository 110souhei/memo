// 暴力的に機能的グラフのクエリを回答する
#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if(!(cin>>T)) return 0;
    while(T--){
        int n,q;
        cin>>n>>q;
        vector<int> f(n);
        for(int i=0;i<n;i++) cin>>f[i];
        // indegree
        vector<int> indeg(n,0);
        for(int i=0;i<n;i++) indeg[f[i]]++;
        queue<int> que;
        for(int i=0;i<n;i++) if(indeg[i]==0) que.push(i);
        vector<int> dist(n,-1), cycle_len(n,0);
        vector<bool> in_cycle(n,false);
        // remove tree nodes
        while(!que.empty()){
            int v=que.front(); que.pop();
            int to=f[v];
            indeg[to]--;
            if(indeg[to]==0) que.push(to);
        }
        // detect cycles
        vector<int> vis(n,false);
        for(int i=0;i<n;i++){
            if(indeg[i]==0) continue;
            if(vis[i]) continue;
            vector<int> cyc;
            int cur=i;
            while(!vis[cur]){
                vis[cur]=true;
                cyc.push_back(cur);
                cur=f[cur];
            }
            int L=cyc.size();
            for(int node:cyc){
                in_cycle[node]=true;
                cycle_len[node]=L;
                dist[node]=0;
            }
        }
        // for non-cycle nodes compute dist and cycle_len
        vector<int> root(n,-1);
        // set root for cycle nodes
        for(int i=0;i<n;i++){
            if(in_cycle[i]) root[i]=i;
        }
        // helper to compute dist and root for a node
        auto compute = [&](int v){
            if(dist[v]!=-1) return;
            vector<int> path;
            int cur=v;
            while(dist[cur]==-1 && !in_cycle[cur]){
                path.push_back(cur);
                cur=f[cur];
            }
            if(in_cycle[cur]){
                // cur is cycle node
                // dist[cur]==0, cycle_len[cur] known, root[cur]==cur
            } else {
                // cur already processed
            }
            int base_dist = dist[cur];
            int base_root = root[cur];
            for(int i=int(path.size())-1;i>=0;--i){
                int node=path[i];
                dist[node]=base_dist+1;
                cycle_len[node]=cycle_len[cur];
                root[node]=base_root;
                base_dist=dist[node];
            }
        };
        for(int i=0;i<n;i++){
            if(dist[i]==-1) compute(i);
        }
        // answer queries
        for(int i=0;i<q;i++){
            int type; cin>>type;
            if(type==0){
                int v; cin>>v;
                cout<<dist[v]<<"\n";
            }else if(type==1){
                int v; cin>>v;
                cout<<cycle_len[v]<<"\n";
            }else if(type==2){
                int u,v; cin>>u>>v;
                cout<<(root[u]==root[v]?"1":"0")<<"\n";
            }else if(type==3){
                int v; long long k; cin>>v>>k;
                int cur=v;
                long long steps=k;
                // move up from tail to cycle
                while(steps>0 && dist[cur]>0){
                    cur=f[cur];
                    steps--;
                }
                if(steps>0){
                    int L=cycle_len[cur];
                    steps%=L;
                    for(long long j=0;j<steps;j++) cur=f[cur];
                }
                cout<<cur<<"\n";
            }
        }
    }
    return 0;
}
