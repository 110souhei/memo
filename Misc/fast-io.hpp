// ライブラリ: 高速なバッファ I/O (fread/fwrite, 64 KiB)

static constexpr int IO_BUF = 1 << 16;   // 64 KiB

/* ---------- 入力 ---------- */
static unsigned char inbuf[IO_BUF];
static size_t inpos = 0, inlen = 0;

static inline unsigned char read_char_raw() {
    if (inpos >= inlen) {
        inlen = fread(inbuf, 1, IO_BUF, stdin);
        inpos = 0;
        if (inlen == 0) return 0;          // EOF
    }
    return inbuf[inpos++];
}

static inline void skip_ws() {
    unsigned char c;
    while ((c = read_char_raw()) <= ' ') {
        if (c == 0) return;                // EOF
    }
    inpos--;                               // last read char is not ws
}

static inline long long read_ll() {
    skip_ws();
    long long x = 0;
    unsigned char c = read_char_raw();
    bool neg = false;
    if (c == '-') {
        neg = true;
        c = read_char_raw();
    }
    while (c >= '0' && c <= '9') {
        x = x * 10 + (c - '0');
        c = read_char_raw();
    }
    return neg ? -x : x;
}

static inline int read_int() {
    return static_cast<int>(read_ll());
}

static inline std::string read_string() {
    skip_ws();
    std::string s;
    unsigned char c = read_char_raw();
    while (c > ' ') {
        s.push_back(static_cast<char>(c));
        c = read_char_raw();
    }
    return s;
}

static inline char read_char() {
    skip_ws();
    return static_cast<char>(read_char_raw());
}

/* ---------- 出力 ---------- */
static unsigned char outbuf[IO_BUF];
static size_t outpos = 0;

static inline void flush_out() {
    if (outpos > 0) {
        fwrite(outbuf, 1, outpos, stdout);
        outpos = 0;
    }
}

static inline void write_char(char c) {
    if (outpos >= IO_BUF) flush_out();
    outbuf[outpos++] = static_cast<unsigned char>(c);
}

static inline void write(const std::string &s) {
    for (char c : s) write_char(c);
}

static inline void write(long long x) {
    if (x == 0) { write_char('0'); return; }

    if (x < 0) { write_char('-'); }
    // magnitude in unsigned long long to safely handle LLONG_MIN
    unsigned long long y = x < 0 ? -(unsigned long long)x : x;
    char tmp[24];
    int idx = 0;
    while (y > 0) {
        tmp[idx++] = static_cast<char>('0' + (y % 10));
        y /= 10;
    }
    for (int i = idx - 1; i >= 0; --i) write_char(tmp[i]);
}

/* ---------- 残りのバッファ出力 ---------- */
struct OutFlusher {
    ~OutFlusher() { flush_out(); }
} out_flusher;
