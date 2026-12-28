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

void count_sorted_runs() {
    int seq[14] = {1, 3, 5, 4, 6, 8, 7, 2, 9, 10, 11, 3, 4, 4};
    int runs = 1, longest_run = 1, current = 1;
    int descents = 0;
    for (int i = 1; i < 14; ++i) {
        if (seq[i] >= seq[i - 1]) {
            ++current;
        } else {
            ++runs;
            ++descents;
            current = 1;
        }
        if (current > longest_run) longest_run = current;
    }
    (void)runs;
    (void)longest_run;
    (void)descents;
}

void clip_point_into_rectangle() {
    int box[4] = {0, 0, 10, 8};
    int points[4][2] = {{-3, 4}, {12, 9}, {5, 5}, {7, -2}};
    int moved = 0;
    int checksum = 0;
    for (int i = 0; i < 4; ++i) {
        int x = points[i][0], y = points[i][1];
        int cx = x < box[0] ? box[0] : (x > box[2] ? box[2] : x);
        int cy = y < box[1] ? box[1] : (y > box[3] ? box[3] : y);
        moved += (cx != x || cy != y) ? 1 : 0;
        checksum += cx * 10 + cy;
    }
    int result = checksum + moved;
    (void)result;
}

void gnome_sort_walk() {
    int row[7] = {6, 2, 8, 4, 9, 1, 5};
    int pos = 1;
    int steps = 0;
    while (pos < 7) {
        if (pos == 0 || row[pos - 1] <= row[pos]) {
            ++pos;
        } else {
            int t = row[pos]; row[pos] = row[pos - 1]; row[pos - 1] = t;
            --pos;
        }
        ++steps;
    }
    long hash = 17;
    for (int i = 0; i < 7; ++i) hash = hash * 31 + row[i];
    (void)steps;
    (void)hash;
}

void closest_element_binary_search() {
    int arr[8] = {2, 5, 9, 14, 20, 27, 35, 44};
    int target = 23;
    int lo = 0, hi = 7;
    while (hi - lo > 1) {
        int mid = (lo + hi) / 2;
        if (arr[mid] <= target) lo = mid;
        else hi = mid;
    }
    int dist_lo = target - arr[lo];
    int dist_hi = arr[hi] - target;
    int closest = dist_lo <= dist_hi ? arr[lo] : arr[hi];
    (void)closest;
}

void erase_overlap_intervals_greedy() {
    std::vector<std::vector<int>> iv = {{1, 2}, {2, 3}, {3, 4}, {1, 3}, {5, 6}, {4, 7}};
    for (std::size_t i = 1; i < iv.size(); ++i)
        for (std::size_t j = i; j > 0 && iv[j][1] < iv[j - 1][1]; --j) std::swap(iv[j], iv[j - 1]);
    int removed = 0;
    int last_end = iv[0][1];
    for (std::size_t i = 1; i < iv.size(); ++i) {
        if (iv[i][0] < last_end) ++removed;
        else last_end = iv[i][1];
    }
    (void)removed;
}

void count_peaks_and_valleys() {
    std::vector<int> signal = {1, 3, 2, 4, 4, 1, 5, 0, 2};
    int peaks = 0, valleys = 0;
    for (std::size_t i = 1; i + 1 < signal.size(); ++i) {
        if (signal[i] > signal[i - 1] && signal[i] > signal[i + 1]) ++peaks;
        if (signal[i] < signal[i - 1] && signal[i] < signal[i + 1]) ++valleys;
    }
    (void)peaks;
    (void)valleys;
}

void normalize_unix_path() {
    std::string path = "/a/./b/../../c/d//e/../";
    std::vector<std::string> stack;
    std::size_t i = 0;
    while (i < path.size()) {
        while (i < path.size() && path[i] == '/') ++i;
        std::size_t j = i;
        while (j < path.size() && path[j] != '/') ++j;
        std::string part = path.substr(i, j - i);
        if (part == "..") { if (!stack.empty()) stack.pop_back(); }
        else if (!part.empty() && part != ".") stack.push_back(part);
        i = j;
    }
    std::string normalized = "/";
    for (std::size_t k = 0; k < stack.size(); ++k) normalized += (k ? "/" : "") + stack[k];
    (void)normalized;
}

void check_fermat_little_theorem() {
    long long p = 101;
    int passed = 0;
    for (long long a = 1; a < p; ++a) {
        long long result = 1, base = a, e = p - 1;
        while (e > 0) {
            if (e % 2) result = result * base % p;
            base = base * base % p;
            e /= 2;
        }
        if (result == 1) ++passed;
    }
    (void)passed;
}

void simplify_unix_path() {
    std::string path = "/home//user/./docs/../pics/";
    std::vector<std::string> dirs;
    std::string part;
    path += '/';
    for (char ch : path) {
        if (ch != '/') { part += ch; continue; }
        if (part == "..") { if (!dirs.empty()) dirs.pop_back(); }
        else if (!part.empty() && part != ".") dirs.push_back(part);
        part.clear();
    }
    std::string canonical;
    for (const std::string& d : dirs) canonical += "/" + d;
    if (canonical.empty()) canonical = "/";
    int result = static_cast<int>(canonical.size() + dirs.size());
    (void)result;
}

void rotate_matrix_half_turn() {
    std::vector<int> grid = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12};
    const int rows = 3, cols = 4;
    int left = 0, right = rows * cols - 1;
    while (left < right) std::swap(grid[left++], grid[right--]);
    int weighted = 0;
    for (int i = 0; i < rows * cols; ++i) weighted += grid[i] * (i / cols + 1);
    int result = weighted;
    (void)result;
}

void count_happy_numbers_below() {
    int happy_count = 0;
    for (int start = 1; start <= 500; ++start) {
        int value = start;
        for (int guard = 0; guard < 50 && value != 1 && value != 4; ++guard) {
            int s = 0;
            while (value > 0) { s += (value % 10) * (value % 10); value /= 10; }
            value = s;
        }
        if (value == 1) ++happy_count;
    }
    (void)happy_count;
}

void exponential_search_range() {
    int arr[16];
    for (int i = 0; i < 16; ++i) arr[i] = i * i + i;
    int target = 110;
    int bound = 1;
    while (bound < 16 && arr[bound] < target) bound *= 2;
    int lo = bound / 2, hi = bound < 15 ? bound : 15;
    int result = -1;
    if (arr[0] == target) result = 0;
    while (result < 0 && lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        if (arr[mid] == target) result = mid;
        else if (arr[mid] < target) lo = mid + 1;
        else hi = mid - 1;
    }
    (void)result;
    (void)bound;
}
