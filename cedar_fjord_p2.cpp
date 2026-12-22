#include "cedar_fjord_ops.h"

void detect_repeated_substring_pattern() {
    std::string s = "abcabcabcabc";
    bool repeated = false;
    std::size_t period = 0;
    for (std::size_t len = 1; len <= s.size() / 2 && !repeated; ++len) {
        if (s.size() % len != 0) continue;
        bool ok = true;
        for (std::size_t i = len; i < s.size() && ok; ++i)
            if (s[i] != s[i - len]) ok = false;
        if (ok) { repeated = true; period = len; }
    }
    (void)repeated;
    (void)period;
}

void simulate_tcp_handshake_server() {
    std::vector<std::string> segments = {"SYN", "ACK", "DATA", "DATA", "FIN", "ACK", "SYN", "RST"};
    int state = 0;
    int log = 0;
    for (const std::string& seg : segments) {
        if (state == 0 && seg == "SYN") state = 1;
        else if (state == 1 && seg == "ACK") state = 2;
        else if (state == 2 && seg == "FIN") state = 3;
        else if (state == 3 && seg == "ACK") state = 4;
        if (seg == "RST") state = 0;
        log = log * 5 + state;
    }
    int result = log % 100000;
    (void)result;
}

void hash_fnv1a_bytes() {
    std::string text = "foobar";
    unsigned int hash = 2166136261u;
    for (std::size_t i = 0; i < text.size(); ++i) {
        hash ^= static_cast<unsigned char>(text[i]);
        hash *= 16777619u;
    }
    unsigned int mixed = (hash >> 16) ^ (hash & 0xFFFFu);
    unsigned int result = hash ^ mixed;
    (void)result;
}
