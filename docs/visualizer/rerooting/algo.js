Viz.define({
    inputHelp: '1 行目に「頂点数 辺数」、続けて辺「u v」を 1 行ずつ (0-indexed)。木だけを受け付ける。',
    presets: [
        {   // 基本の例
            name: '基本の例',
            text: '8 7\n0 1\n0 2\n1 3\n1 4\n2 5\n5 6\n5 7',
        },
        {   //一本道
            name: '一本道',
            text: '6 5\n0 1\n1 2\n2 3\n3 4\n4 5',
        },
        {   //星形
            name: '星形',
            text: '7 6\n0 1\n0 2\n0 3\n0 4\n0 5\n0 6',
        },
    ],
    random() {
        const n = Viz.rand(8,10);
        return Viz.randomGraph({ n, m: n-1, weighted:false, loops:false, connected:true, simple:true });
    },
    parse(text) {
        const { n, edges } = Viz.parseGraph(text, { maxN:14, maxM:13, loops:false });
        if (edges.length !== n-1) {
            Viz.fail('木にしてください (辺は頂点数 - 1 本で、全部つながっていること)');
        }
        const adj = Array.from({length:n},()=>[]);
        edges.forEach(e=>{ adj[e.u].push(e.v); adj[e.v].push(e.u); });
        const seen = Array(n).fill(false);
        const q=[0]; seen[0]=true;
        for (let i=0;i<q.length;i++){
            const v=q[i];
            for(const u of adj[v]) if(!seen[u]){ seen[u]=true; q.push(u); }
        }
        if (q.length!==n) {
            Viz.fail('木にしてください (辺は頂点数 - 1 本で、全部つながっていること)');
        }
        return { n, edges };
    },
    run({ n, edges }, step) {
        const adj = Array.from({length:n},()=>[]);
        edges.forEach(e=>{ adj[e.u].push(e.v); adj[e.v].push(e.u); });
        const parent = Array(n).fill(-1), children = Array.from({length:n},()=>[]);
        const order=[]; const q=[0]; parent[0]=-2;
        while(q.length){
            const v=q.shift(); order.push(v);
            for(const u of adj[v]) if(parent[u]===-1){
                parent[u]=v; children[v].push(u); q.push(u);
            }
        }
        const edgeList=[], edgeIdxOfChild=Array(n).fill(-1);
        children.forEach((chs,v)=>chs.forEach((c,i)=>{ edgeIdxOfChild[c]=edgeList.length; edgeList.push({u:v,v:c}); }));
        const size=Array(n).fill(null), sum=Array(n).fill(null), ans=Array(n).fill(null);
        let cur=-1, nowEdgeUp=-1, nowEdgesDown=[];
        function views(){
            const tree={type:'tree',name:'木 (根は頂点 0)', nodes:[]};
            for(let v=0;v<n;v++){
                let nodeState='';
                if(ans[v]!=null) nodeState='done';
                else if(size[v]!=null && sum[v]!=null) nodeState='active';
                if(v===cur) nodeState+=' cur';
                tree.nodes.push({
                    parent:parent[v]===-2?-1:parent[v],
                    label: v.toString(),
                    sub: ans[v]!=null?ans[v]:sum[v]!=null?sum[v]:null,
                    state: nodeState,
                    group:0,
                    edgeLabel:'',
                    edgeState: v!==0&&(nowEdgeUp===edgeIdxOfChild[v]||nowEdgesDown.includes(v))?'now':''
                });
            }
            const table={type:'table',name:'値',head:order.map((_,v)=>v),rows:[
                {name:'size',cells:size},
                {name:'sum',cells:sum},
                {name:'ans',cells:ans}
            ]};
            return [tree,table];
        }
        // 初期状態
        step(['root'],'頂点 0 を根にして、葉から順に計算する。',views());
        // down
        const revOrder=order.slice().reverse();
        for(const v of revOrder){
            cur=v;
            nowEdgesDown=children[v].slice();
            if(children[v].length===0){ size[v]=1; sum[v]=0; }
            else{
                size[v]=1; let s=0;
                for(const c of children[v]){ size[v]+=size[c]; s+=sum[c]+size[c]; }
                sum[v]=s;
            }
            const msg=children[v].length===0?
                `頂点 ${v} は葉なので、size = 1、sum = 0。`:
                `頂点 ${v}: 子は ${children[v].join(', ')}。size = ${size[v]}、sum = ${sum[v]}。`;
            step(['down'],msg,views());
            nowEdgesDown=[]; cur=-1;
        }
        // first
        ans[0]=sum[0];
        cur=0;
        step(['first'],`根の答えは ans[0] = sum[0] = ${ans[0]}。`,views());
        cur=-1;
        // up
        for(const v of order){
            for(const u of children[v]){
                cur=u; nowEdgeUp=edgeIdxOfChild[u];
                ans[u]=ans[v]-size[u]+(n-size[u]);
                const msg=`根を ${v} から ${u} へ移す: ans[${u}] = ans[${v}] - size[${u}] + (N - size[${u}]) = ${ans[v]} - ${size[u]} + ${n - size[u]} = ${ans[u]}。`;
                step(['up'],msg,views());
                nowEdgeUp=-1; cur=-1;
            }
        }
        let bestIdx=0,bestVal=ans[0];
        for(let i=1;i<n;i++)if(ans[i]<bestVal){bestVal=ans[i];bestIdx=i;}
        step(['end'],`全部の頂点を根にしたときの距離の和が求まった。最小は頂点 ${bestIdx} の ${bestVal}。`,views());
        return ans;
    },
});
