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

## Common mistakes (avoid them)
- Messages in a page file that contain `${...}` are JavaScript template literals: compute every `${...}` from the current values and keep all other characters exactly as they are. `[A | B]` is not used in messages; the page file says in words when a part is added.
- Variable names left in messages: write `点 ${p} を積む`, never `点 p を積む`.
- A value that is not known yet is null (blank cell), not 0, '-' or 'null'. Infinity is the string '∞'.
- 'off' is only for elements that are excluded or finished, not for elements that were not looked at yet.
- The state of a finished element or edge must still be there in all later steps: keep it in an array, do not derive it from the current step only.
- The edges between a node and its parent in a tree view are drawn automatically. Never pass them again as `links`; mark them with `edgeState` of the child.
- A mark that belongs to one operation or query (visited, used, range) must be cleared when the next operation starts.
- Use only states that the page file mentions.
- `parse` must return exactly the object that the page file describes; the tester passes it to another program.
- views() must return the same views in every step, also in the first and the last one.
- Change the variables first, then call `step`: the picture must already show what the message says (the value is written, the item is popped, the edge is marked). Never call `step` before the assignment that the message describes.
- The message says only what happened in this step. Do not announce a result before the views contain it.
- A blank label of a graph or tree node shows the node index. Pass '·' for a node that has nothing to show.
- Binary trees: children are drawn in index order, so create the left child before the right child.
- `pos` is a place on the 720 x 440 canvas, never coordinates of the input. Use a plane view for points with coordinates. Keep two nodes at least 80 apart and do not put three connected nodes on one line.

## Views (every view has `type` and a Japanese `name`)
- { type: 'graph', name, directed, nodes: [{ label, sub, state, group }], edges: [{ u, v, label, state, group }] }
  A node may have `pos: [x, y]` (0..720, 0..440), its initial place when the preset has no pos. label defaults to the vertex number; sub is a small text of at most 6 characters inside the circle; edge label is e.g. the weight. At most 20 nodes.
- { type: 'tree', name, nodes: [{ parent, label, sub, state, group, edgeLabel, edgeState }], links: [{ u, v, state, group }] }
  parent is a node index or -1 for a root (several roots are allowed); nodes may be added from step to step; children are drawn in index order; links are extra curved arrows (failure links etc.). At most 40 nodes.
- { type: 'plane', name, points: [{ x, y, label, state, group }], lines: [{ from: [x, y], to: [x, y], state, group }], polygons: [{ points: [[x, y], ...], state, group }], circles: [{ x, y, r, state, group }], fitLines } (the box fits the points, polygons and circles; lines may go outside and are cut off. Set fitLines: true when the lines must be fully visible, e.g. graphs of functions)
  Mathematical coordinates (y up), scaled automatically to all points.
- { type: 'bars', name, values: [{ v, label, state, group }], boxes: [{ from, to, height, state, group, label }] }
  v >= 0; a box covers the bars from..to (inclusive) up to the given height.
- { type: 'table', name, head: [...], rows: [{ name, cells: [...] }] }
  head is optional (column labels). A cell is null (blank), a string/number, or { v, state, group }. Cells whose value differs from the previous step are emphasized automatically. At most 26 columns.
- { type: 'list', name, items: [...], vertical }
  items like cells. For a stack (bottom first) or a queue (front first), or with vertical: true for a list of results. An empty list is shown as 空.

## Helpers on Viz
- Viz.fail(message): throws Error(message).
- Viz.fmt(v, digits = 3): a number as text with at most `digits` decimals, no trailing zeros, never -0.
- Viz.intLines(text, message) -> number[][]: the non-blank lines split into integers; fails with the message if something is not an integer.
- Viz.rand(a, b): random integer, a <= x <= b. Viz.shuffle(array): new shuffled array.
- Viz.parseGraph(text, { maxN, maxM, weighted, minW, maxW, loops }) -> { n, edges: [{ u, v, w }] }: first line "N M", then "u v" or "u v w" (0-indexed). loops (default false): allow self-loops. Defaults maxN 12, maxM 30, minW 0, maxW 99.
- Viz.parseArray(text, { min, max, lo, hi }) -> number[]: integers separated by spaces; min..max is the allowed length (default 1..16), lo..hi the allowed value (default -99..99).
- Viz.parsePoints(text, { min, max, lo, hi }) -> [[x, y], ...]: one "x y" per line, integers; defaults 1..30 points, -100..100.
- Viz.parseQueries(text, { forms, array, maxQ }) -> { a, queries: [{ kind, args }] }: if `array` (the options of parseArray) is given, the first non-blank line is the array a. Every other line is a query of one of the forms, e.g. forms ['set p x', 'min l r']: `set 2 5` -> { kind: 'set', args: [2, 5] }. Arguments are integers. Default maxQ 12; at least one query is required. Check the ranges of the arguments yourself with Viz.fail.
- Viz.parseWords(text, { min, max, maxLen }) -> string[]: one word per line (ASCII letters and digits); defaults 1..8 words, maxLen 20.
- Viz.randomGraph({ n, m, weighted, minW, maxW, acyclic, connected, simple }) -> text in the parseGraph format, no self-loops, no duplicate edges; acyclic: every edge goes forward in a random vertex order; connected: first a random spanning tree (as an undirected graph); simple: not both u-v and v-u.
- Viz.randomArray(length, lo, hi) -> text. Viz.randomWord(length, letters) -> string.
