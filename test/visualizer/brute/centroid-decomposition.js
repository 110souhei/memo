module.exports = (input, result) => {
    const n = input.n;
    const edges = input.edges;

    const graph = Array.from({ length: n }, () => []);
    for (const { u, v } of edges) {
        graph[u].push(v);
        graph[v].push(u);
    }

    const p = result;
    if (!Array.isArray(p) || p.length !== n) {
        return "Parent array length mismatch";
    }

    let rootCount = 0;
    let root = -1;
    for (let i = 0; i < n; i++) {
        const parent = p[i];
        if (parent === -1) {
            rootCount++;
            root = i;
        } else {
            if (parent < 0 || parent >= n || parent === i) {
                return "Invalid parent at node " + i;
            }
        }
    }
    if (rootCount !== 1) {
        return "Root count mismatch";
    }

    for (let i = 0; i < n; i++) {
        const visited = new Set();
        let cur = i;
        while (cur !== -1) {
            if (visited.has(cur)) {
                return "Cycle detected at node " + i;
            }
            visited.add(cur);
            cur = p[cur];
        }
    }

    const children = Array.from({ length: n }, () => []);
    for (let i = 0; i < n; i++) {
        const parent = p[i];
        if (parent !== -1) {
            children[parent].push(i);
        }
    }

    const SSet = Array(n);
    const SArray = Array(n);
    function getSubtree(c) {
        if (SSet[c]) return SSet[c];
        const nodes = new Set();
        const arr = [];
        const stack = [c];
        while (stack.length) {
            const node = stack.pop();
            if (nodes.has(node)) continue;
            nodes.add(node);
            arr.push(node);
            for (const ch of children[node]) stack.push(ch);
        }
        SSet[c] = nodes;
        SArray[c] = arr;
        return nodes;
    }

    for (let i = 0; i < n; i++) getSubtree(i);

    function keyFromSet(set) {
        const arr = Array.from(set).sort((a, b) => a - b);
        return arr.join(',');
    }

    const childKeyMap = Array(n);
    for (let c = 0; c < n; c++) {
        const map = new Map();
        for (const d of children[c]) {
            map.set(keyFromSet(SSet[d]), d);
        }
        childKeyMap[c] = map;
    }

    for (let c = 0; c < n; c++) {
        const nodeSet = SSet[c];
        let edgeCnt = 0;
        for (const u of nodeSet) {
            for (const v of graph[u]) {
                if (nodeSet.has(v)) edgeCnt++;
            }
        }
        edgeCnt /= 2;
        if (edgeCnt !== nodeSet.size - 1) {
            return "S(" + c + ") not connected";
        }

        const usedChild = new Set();
        const visitedComp = new Set();
        for (const u of nodeSet) {
            if (u === c) continue;
            if (!visitedComp.has(u)) {
                const compSet = new Set();
                const stack = [u];
                while (stack.length) {
                    const cur = stack.pop();
                    if (visitedComp.has(cur) || cur === c) continue;
                    visitedComp.add(cur);
                    compSet.add(cur);
                    for (const nb of graph[cur]) {
                        if (nodeSet.has(nb) && nb !== c && !visitedComp.has(nb))
                            stack.push(nb);
                    }
                }
                const compSize = compSet.size;
                const maxSize = Math.floor(nodeSet.size / 2);
                if (compSize > maxSize) {
                    return "Component too large at node " + c;
                }
                const compKey = keyFromSet(compSet);
                const child = childKeyMap[c].get(compKey);
                if (child === undefined) {
                    return "Component not matched to any child at node " + c;
                }
                if (usedChild.has(child)) {
                    return "Component matched multiple times at node " + c;
                }
                usedChild.add(child);
            }
        }
        if (usedChild.size !== children[c].length) {
            return "Component count mismatch at node " + c;
        }
    }

    return result;
};
