module.exports = input => {
    const { grid, pat } = input;
    const H = grid.length;
    const W = grid[0].length;
    const R = pat.length;
    const C = pat[0].length;
    const ans = [];
    for (let r = 0; r + R <= H; r++) {
        for (let c = 0; c + C <= W; c++) {
            let ok = true;
            for (let i = 0; i < R && ok; i++) {
                for (let j = 0; j < C; j++) {
                    if (grid[r + i][c + j] !== pat[i][j]) {
                        ok = false;
                        break;
                    }
                }
            }
            if (ok) ans.push([r, c]);
        }
    }
    return ans;
};
