#include <bits/stdc++.h>
#include "../../Misc/fast-io.hpp"

int main() {
    // Read number of test cases
    int T = read_int();
    for (int tc = 0; tc < T; ++tc) {
        int N = read_int();
        for (int i = 0; i < N; ++i) {
            long long x = read_ll();
            write(x);
            write_char(' ');
        }
        if (N == 0) write_char(' ');
        std::string S = read_string();      // qualified name
        char C = read_char();
        write(S);
        write_char(' ');
        write_char(C);
        write_char('\n');
    }
    return 0;
}
