// ニムの積の定義 (mex) で作った表。小さい方が 31 以下のときだけ確かめる
const A = 256, B = 32, t = Array.from({ length: A }, () => new Uint8Array(B));
for (let a = 0; a < A; a++) for (let b = 0; b < B; b++) {
    const seen = new Uint8Array(1024);
    for (let i = 0; i < a; i++) for (let j = 0; j < b; j++) seen[t[i][b] ^ t[a][j] ^ t[i][j]] = 1;
    let v = 0;
    while (seen[v]) v++;
    t[a][b] = v;
}
module.exports = ({ a, b }, result) => Math.min(a, b) < B ? t[Math.max(a, b)][Math.min(a, b)] : result;
