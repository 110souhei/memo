// 入力の読み取りと、ランダムなデータ作り。全ページで Viz.xxx として使う
const Viz = {
    // 失敗処理
    fail(message) {
        throw new Error(message);
    },

    // 乱数/シャッフルユーティリティ
    rand(a, b) {          // 簡単な整数乱数 (a <= x <= b)
        return Math.floor(Math.random() * (b - a + 1)) + a;
    },

    shuffle(array) {      // 配列を新しくシャッフルして返す
        const a = array.slice();
        for (let i = a.length - 1; i > 0; i--) {
            const j = Viz.rand(0, i);
            [a[i], a[j]] = [a[j], a[i]];
        }
        return a;
    },

    // 小数を digits 桁までで書く (末尾の 0 と -0 は出さない)
    fmt(v, digits = 3) {
        return String(+v.toFixed(digits));
    },

    // 整数だけの行に分ける (空行は無視)。整数でないものがあれば message で失敗する
    intLines(text, message) {
        return text.split('\n').filter(l => l.trim()).map(l => {
            const t = l.trim().split(/\s+/);
            if (!t.every(x => /^-?\d+$/.test(x))) Viz.fail(message);
            return t.map(Number);
        });
    },

    // 文字列のパーサー
    parseGraph(text, { maxN = 12, maxM = 30, weighted = false, minW = 0, maxW = 99, loops = false } = {}) {
        // すべての行を保持（空行も含む）し、実際の行番号を保つ
        const lines = text.split('\n');
        const getLine = i => i + 1; // 1 ベース

        // ---------- 1 行目(頂点数と辺数) ----------
        const top = Math.max(0, lines.findIndex(l => l.trim()));
        const first = lines[top].trim().split(/\s+/);
        if (first.length !== 2 || !first.every(t => /^-?\d+$/.test(t))) {
            Viz.fail('1 行目は「頂点数 辺数」を整数 2 つで書いてください');
        }
        const n = +first[0];
        const m = +first[1];
        if (n < 1 || n > maxN) Viz.fail(`頂点数は 1〜${maxN} にしてください`);
        if (m < 0 || m > maxM) Viz.fail(`辺数は 0〜${maxM} にしてください`);

        // ---------- それ以降の行(辺) ----------
        const edges = [];
        for (let i = top + 1; i < lines.length; i++) {
            const line = lines[i];
            if (!line.trim()) continue; // 空行は無視
            const tokens = line.trim().split(/\s+/);
            const expected = weighted ? 3 : 2;
            if (tokens.length !== expected || !tokens.every(t => /^-?\d+$/.test(t))) {
                if (weighted) {
                    Viz.fail(`${getLine(i)} 行目は「u v w」を整数 3 つで書いてください`);
                } else {
                    Viz.fail(`${getLine(i)} 行目は「u v」を整数 2 つで書いてください`);
                }
            }
            const u = +tokens[0];
            const v = +tokens[1];
            if (u < 0 || u >= n || v < 0 || v >= n) {
                Viz.fail(`${getLine(i)} 行目: 頂点は 0〜${n - 1} で指定してください`);
            }
            if (!loops && u === v) {
                Viz.fail(`${getLine(i)} 行目: 自己ループは使えません`);
            }
            if (weighted) {
                const w = +tokens[2];
                if (w < minW || w > maxW) {
                    Viz.fail(`${getLine(i)} 行目: 重みは ${minW}〜${maxW} にしてください`);
                }
                edges.push({ u, v, w });
            } else {
                edges.push({ u, v, w: 1 });
            }
        }
        if (edges.length !== m) {
            Viz.fail(`辺が ${edges.length} 本あります (1 行目の辺数は ${m})`);
        }
        return { n, edges };
    },

    parseArray(text, { min = 1, max = 16, lo = -99, hi = 99 } = {}) {
        const lines = text.split('\n');
        const tokens = [];
        for (let i = 0; i < lines.length; i++) {
            const line = lines[i];
            if (!line || !line.trim()) continue;
            const ts = line.trim().split(/\s+/);
            ts.forEach(t => {
                if (!/^-?\d+$/.test(t)) {
                    Viz.fail('整数を空白で区切って書いてください');
                }
                const v = +t;
                if (v < lo || v > hi) {
                    Viz.fail(`値は ${lo}〜${hi} にしてください`);
                }
                tokens.push(v);
            });
        }
        if (tokens.length < min || tokens.length > max) {
            Viz.fail(`要素数は ${min}〜${max} 個にしてください`);
        }
        return tokens;
    },

    parsePoints(text, { min = 1, max = 30, lo = -100, hi = 100 } = {}) {
        const lines = text.split('\n');
        const points = [];
        for (let i = 0; i < lines.length; i++) {
            const line = lines[i];
            if (!line || !line.trim()) continue;
            const tokens = line.trim().split(/\s+/);
            if (tokens.length !== 2 || !tokens.every(t => /^-?\d+$/.test(t))) {
                Viz.fail(`${i + 1} 行目は「x y」を整数 2 つで書いてください`);
            }
            const x = +tokens[0];
            const y = +tokens[1];
            if (x < lo || x > hi || y < lo || y > hi) {
                Viz.fail(`${i + 1} 行目: 座標は ${lo}〜${hi} にしてください`);
            }
            points.push([x, y]);
        }
        if (points.length < min || points.length > max) {
            Viz.fail(`点の数は ${min}〜${max} 個にしてください`);
        }
        return points;
    },

    // 1 行目の数列と、「set p x」のような操作の列を読む
    parseQueries(text, { forms, array = null, maxQ = 12 }) {
        const lines = text.split('\n');
        // 操作の名前 → 引数の個数
        const formMap = {};
        forms.forEach(f => {
            const parts = f.trim().split(/\s+/);
            const kind = parts[0];
            const argCount = parts.length - 1;
            formMap[kind] = argCount;
        });

        let a = null;
        let startIdx = 0;
        if (array) {
            let found = false;
            for (let i = 0; i < lines.length; i++) {
                const line = lines[i];
                if (!line || !line.trim()) continue;
                a = Viz.parseArray(line, array);
                startIdx = i + 1;
                found = true;
                break;
            }
            if (!found) {
                Viz.fail('1 行目に数列を書いてください');
            }
        }

        const queries = [];
        for (let i = startIdx; i < lines.length; i++) {
            const line = lines[i];
            if (!line || !line.trim()) continue;
            const tokens = line.trim().split(/\s+/);
            const kind = tokens[0];
            if (!(kind in formMap)) {
                Viz.fail(`${i + 1} 行目は ${forms.map(f => `「${f}」`).join('か')} の形で書いてください`);
            }
            const expected = formMap[kind];
            const argsTokens = tokens.slice(1);
            if (argsTokens.length !== expected || !argsTokens.every(t => /^-?\d+$/.test(t))) {
                Viz.fail(`${i + 1} 行目は ${forms.map(f => `「${f}」`).join('か')} の形で書いてください`);
            }
            const args = argsTokens.map(Number);
            queries.push({ kind, args });
        }

        if (queries.length < 1 || queries.length > maxQ) {
            Viz.fail(`操作は 1〜${maxQ} 個にしてください`);
        }

        return { a, queries };
    },

    parseWords(text, { min = 1, max = 8, maxLen = 20 } = {}) {
        const lines = text.split('\n');
        const words = [];
        for (let i = 0; i < lines.length; i++) {
            const line = lines[i];
            if (!line || !line.trim()) continue;
            const w = line.trim();
            if (!/^[A-Za-z0-9]+$/.test(w)) {
                Viz.fail(`${i + 1} 行目: 半角の英数字だけで書いてください`);
            }
            if (w.length > maxLen) {
                Viz.fail(`${i + 1} 行目: ${maxLen} 文字以内にしてください`);
            }
            words.push(w);
        }
        if (words.length < min || words.length > max) {
            Viz.fail(`文字列は ${min}〜${max} 個にしてください`);
        }
        return words;
    },

    // ランダムデータ生成
    randomGraph({ n, m, weighted = false, minW = 0, maxW = 99, acyclic = false, connected = false, simple = false } = {}) {
        if (n <= 0) Viz.fail('頂点数は 1〜∞ にしてください');
        // 可能な最大辺数を計算
        let maxEdges;
        if (acyclic) {
            maxEdges = n * (n - 1) / 2; // forward only
        } else {
            maxEdges = n * (n - 1); // directed, no loops
        }
        if (simple && !acyclic) {
            maxEdges = Math.floor(maxEdges / 2);
        }
        if (m > maxEdges) m = maxEdges;

        const order = Viz.shuffle([...Array(n).keys()]); // ランダム順
        const idxInOrder = Array(n);
        order.forEach((v, i) => idxInOrder[v] = i);

        const addEdge = (u, v, set, edgesArray) => {
            if (!simple || !set.has(`${v},${u}`)) {
                set.add(`${u},${v}`);
                if (weighted) {
                    const w = Viz.rand(minW, maxW);
                    edgesArray.push({ u, v, w });
                } else {
                    edgesArray.push({ u, v, w: 1 });
                }
                return true;
            }
            return false;
        };

        const edgesArray = [];
        const edgeSet = new Set();

        // ---------- 連結化 ----------
        if (connected) {
            for (let i = 1; i < n; i++) {
                const parent = order[Viz.rand(0, i - 1)];
                const child = order[i];
                addEdge(parent, child, edgeSet, edgesArray);
            }
        }

        // ---------- 残りの辺 ----------
        let remaining = m - edgesArray.length;
        while (remaining > 0) {
            // 1) すべての候補を生成
            const candidates = [];
            for (let u = 0; u < n; u++) {
                for (let v = 0; v < n; v++) {
                    if (u === v) continue;
                    if (acyclic && idxInOrder[u] >= idxInOrder[v]) continue;
                    const key = `${u},${v}`;
                    if (edgeSet.has(key)) continue;
                    if (simple && edgeSet.has(`${v},${u}`)) continue;
                    candidates.push([u, v]);
                }
            }
            if (candidates.length === 0) break;
            const [u, v] = Viz.shuffle(candidates)[0];
            addEdge(u, v, edgeSet, edgesArray);
            remaining--;
        }

        // ---------- 出力 ----------
        const lines = [];
        lines.push(`${n} ${edgesArray.length}`);
        edgesArray.forEach(e => {
            if (weighted) lines.push(`${e.u} ${e.v} ${e.w}`);
            else lines.push(`${e.u} ${e.v}`);
        });
        return lines.join('\n');
    },

    randomArray(length, lo = -99, hi = 99) {
        const arr = [];
        for (let i = 0; i < length; i++) {
            arr.push(Viz.rand(lo, hi));
        }
        return arr.join(' ');
    },

    randomWord(length, letters = 'ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789') {
        let word = '';
        for (let i = 0; i < length; i++) {
            word += letters[Viz.rand(0, letters.length - 1)];
        }
        return word;
    }
};

if (typeof module !== 'undefined') module.exports = Viz;
