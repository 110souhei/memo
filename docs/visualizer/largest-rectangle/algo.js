/**
 * largest-rectangle/algo.js
 * Visualizer for the Largest Rectangle in a Histogram
 */

Viz.define({
    // Input description: space-separated heights (0–20, 1–16 numbers)
    inputHelp: '棒の高さを空白で区切って書く (0〜20、16 本まで) です。',

    // Preset examples
    presets: [
        {
            name: '基本の例',
            text: '2 1 4 5 1 3 3 4',
        },
        {
            name: '増えてから減る',
            text: '1 2 3 4 5 4 3 2 1',
        },
        {
            name: '同じ高さ',
            text: '3 3 3 3 3',
        },
        {
            name: '谷がある',
            text: '6 5 2 4 6 5 1 3',
        },
    ],

    // Random input generator
    random() {
        // 9 numbers 1..10
        return Viz.randomArray(9, 1, 10);
    },

    // Parser
    parse(text) {
        return Viz.parseArray(text, { min: 1, max: 16, lo: 0, hi: 20 });
    },

    // Main algorithm
    run(h, step) {
        const n = h.length;
        const S = [];                    // stack of indices
        const popped = new Set();        // already popped indices (for state)
        let best = 0;
        let bestLeft = 0, bestRight = -1, bestH = 0;
        let curIdx = -1;                 // current scanning index

        // Build view objects from current state.
        function views(currPop = null) {
            // Bars
            const bars = {
                type: 'bars',
                name: 'ヒストグラム',
                values: h.map((v, i) => {
                    let state = '';
                    if (S.includes(i)) state += 'active';
                    if (popped.has(i)) state += ' off';
                    if (i === curIdx) state += ' cur';
                    if (best > 0 && i >= bestLeft && i <= bestRight) state += ' done';
                    return { v, state };
                }),
                // Box for the current best rectangle
                boxes: [
                    ...(best > 0
                        ? [{ from: bestLeft, to: bestRight, height: bestH, state: 'done', group: 0 }]
                        : []),
                    ...(currPop
                        ? [
                              {
                                  from: currPop.left,
                                  to: currPop.right,
                                  height: currPop.h,
                                  state: 'alt',
                                  label: String(currPop.area),
                              },
                          ]
                        : []),
                ],
            };

            // Current stack view
            const stack = {
                type: 'list',
                name: 'S (右が上)',
                items: [...S],
            };

            // Max area list
            const maxArea = {
                type: 'list',
                name: '最大の面積',
                items: [best],
                vertical: true,
            };

            return [bars, stack, maxArea];
        }

        // Initial step
        step(['init'], 'スタックは空、最大の面積は 0。', views());
        for (let i = 0; i <= n; i++) {
            curIdx = i;
            const hCur = i === n ? 0 : h[i];

            // Pop while stack top height >= hCur
            while (S.length > 0 && h[S[S.length - 1]] >= hCur) {
                const j = S.pop();
                popped.add(j);
                const left = S.length === 0 ? 0 : S[S.length - 1] + 1;
                const width = i - left;
                const area = h[j] * width;
                const oldBest = best;
                if (area > oldBest) {
                    best = area;
                    bestLeft = left;
                    bestRight = i - 1;
                    bestH = h[j];
                }

                const messageBase =
                    i === n
                        ? `右端に着いたので、棒 ${j} の右端が決まる。幅 ${width} × 高さ ${h[j]} = ${area}。`
                        : `h[${j}] = ${h[j]} ≧ h[${i}] = ${hCur} なので、棒 ${j} の右端が決まる。幅 ${width} × 高さ ${h[j]} = ${area}。`;
                const message = area > oldBest ? messageBase + '最大を更新。' : messageBase;

                step(
                    ['pop', 'left'],
                    message,
                    views({ left, right: i - 1, h: h[j], area })
                );
            }

            if (i === n) break;

            // Push current index onto the stack
            S.push(i);
            step(['scan', 'push'], `棒 ${i} (高さ ${h[i]}) を S に積む。`, views());
        }

        // Final step
        step(['end'], `最大の長方形の面積は ${best}。`, views());
        return best;
    },
});
