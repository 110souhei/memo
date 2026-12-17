# Contract of docs/visualizer (step-by-step algorithm visualizers)

Every page `docs/visualizer/<name>/` has a generated `index.html` (static text: title, definition, pseudo-code, legend, problems) and a hand-specified `algo.js`. Scripts are classic browser scripts (no modules), loaded in this order: common/helpers.js, common/views.js, common/core.js, algo.js. They share one global object `Viz`.

## algo.js
One call, no DOM access, 4-space indent, short Japanese comments. Helper functions may be declared above it.

    Viz.define({
        inputHelp: 'one Japanese sentence that describes the input format',
        presets: [{ name: '基本の例', text: '...', pos: [[x, y], ...] }, ...],  // pos is optional, only for a main view of type graph
        random() { return text; },       // a random valid input
        parse(text) { return input; },   // throws through Viz.fail(message) on bad input
        run(input, step) { ...; return result; },  // emits every step, returns the final answer (JSON-able)
    });

`step(at, msg, views)` records one step.
- at: array of keys of pseudo-code lines that are executed in this step (the keys are the text before `|` in the pseudo-code section of the page file). Use only keys that exist.
- msg: one or two short Japanese sentences with the concrete values: what happens and why.
- views: array of view objects. It is deep-copied at once, so the same mutable arrays may be passed every time. The same views (same order, type and name) must be passed in every step; the first one is the large main view, the others are shown at the side. Write one local function `views()` that builds them from the current variables.
- The first step shows the initial state, the last step states the answer.
- Typical run: 10 to 60 steps for the presets. Never more than 400 for the largest allowed input.

## States
`state` is a string with zero or more space-separated words; `group` (0, 1, 2, ...) selects the hue of 'done'.
- 'active': dark fill. In progress / in the stack or queue / inside the current window.
- 'done': colored by `group` (default 0). Decided, part of the answer.
- 'range': light gray fill. Being compared or looked at.
- 'cur': an outline ring, may be combined, e.g. 'active cur'. The element being processed now.
- 'off': faded. Excluded, not needed any more.
- '' or undefined: plain.
For edges, lines and links: 'use' solid dark, 'alt' dashed dark, 'skip' dotted gray, 'done' colored by group, 'now' extra thick (may be combined, e.g. 'use now'), '' thin gray.

## Views (every view has `type` and a Japanese `name`)
- { type: 'graph', name, directed, nodes: [{ label, sub, state, group }], edges: [{ u, v, label, state, group }] }
  label defaults to the vertex number; sub is a small text of at most 6 characters inside the circle; edge label is e.g. the weight. At most 20 nodes.
- { type: 'tree', name, nodes: [{ parent, label, sub, state, group, edgeLabel, edgeState }], links: [{ u, v, state, group }] }
  parent is a node index or -1 for a root (several roots are allowed); nodes may be added from step to step; children are drawn in index order; links are extra curved arrows (failure links etc.). At most 40 nodes.
- { type: 'plane', name, points: [{ x, y, label, state, group }], lines: [{ from: [x, y], to: [x, y], state, group }], polygons: [{ points: [[x, y], ...], state, group }], circles: [{ x, y, r, state, group }] }
  Mathematical coordinates (y up), scaled automatically to all points.
- { type: 'bars', name, values: [{ v, label, state, group }], boxes: [{ from, to, height, state, group, label }] }
  v >= 0; a box covers the bars from..to (inclusive) up to the given height.
- { type: 'table', name, head: [...], rows: [{ name, cells: [...] }] }
  head is optional (column labels). A cell is null (blank), a string/number, or { v, state, group }. Cells whose value differs from the previous step are emphasized automatically. At most 26 columns.
- { type: 'list', name, items: [...], vertical }
  items like cells. For a stack (bottom first) or a queue (front first), or with vertical: true for a list of results. An empty list is shown as 空.

## Helpers on Viz
- Viz.fail(message): throws Error(message).
- Viz.rand(a, b): random integer, a <= x <= b. Viz.shuffle(array): new shuffled array.
- Viz.parseGraph(text, { maxN, maxM, weighted, minW, maxW, loops }) -> { n, edges: [{ u, v, w }] }: first line "N M", then "u v" or "u v w" (0-indexed). loops (default false): allow self-loops. Defaults maxN 12, maxM 30, minW 0, maxW 99.
- Viz.parseArray(text, { min, max, lo, hi }) -> number[]: integers separated by spaces; min..max is the allowed length (default 1..16), lo..hi the allowed value (default -99..99).
- Viz.parsePoints(text, { min, max, lo, hi }) -> [[x, y], ...]: one "x y" per line, integers; defaults 1..30 points, -100..100.
- Viz.parseWords(text, { min, max, maxLen }) -> string[]: one word per line (ASCII letters and digits); defaults 1..8 words, maxLen 20.
- Viz.randomGraph({ n, m, weighted, minW, maxW, acyclic, connected, simple }) -> text in the parseGraph format, no self-loops, no duplicate edges; acyclic: every edge goes forward in a random vertex order; connected: first a random spanning tree (as an undirected graph); simple: not both u-v and v-u.
- Viz.randomArray(length, lo, hi) -> text. Viz.randomWord(length, letters) -> string.
