#include "sable_compass.h"

void compare_semantic_versions() {
    std::string v1 = "1.10.3", v2 = "1.9.12";
    std::vector<int> parts1, parts2;
    for (int which = 0; which < 2; ++which) {
        const std::string& v = which == 0 ? v1 : v2;
        int value = 0;
        for (std::size_t i = 0; i <= v.size(); ++i) {
            if (i == v.size() || v[i] == '.') {
                (which == 0 ? parts1 : parts2).push_back(value);
                value = 0;
            } else if (v[i] >= '0' && v[i] <= '9') {
                value = value * 10 + (v[i] - '0');
            }
        }
    }
    int cmp = 0;
    for (std::size_t i = 0; i < 3 && cmp == 0; ++i) {
        int a = i < parts1.size() ? parts1[i] : 0, b = i < parts2.size() ? parts2[i] : 0;
        if (a != b) cmp = a > b ? 1 : -1;
    }
    (void)cmp;
}

void decode_base58_text() {
    const std::string alphabet = "123456789ABCDEFGHJKLMNPQRSTUVWXYZabcdefghijkmnopqrstuvwxyz";
    std::string encoded = "2gPih";
    std::vector<unsigned int> bytes(1, 0u);
    for (char ch : encoded) {
        unsigned int carry = static_cast<unsigned int>(alphabet.find(ch));
        for (std::size_t i = 0; i < bytes.size(); ++i) {
            carry += bytes[i] * 58u;
            bytes[i] = carry & 0xFFu;
            carry >>= 8;
        }
        while (carry != 0u) {
            bytes.push_back(carry & 0xFFu);
            carry >>= 8;
        }
    }
    unsigned int checksum = 0u;
    for (std::size_t i = 0; i < bytes.size(); ++i) checksum += bytes[i] << (i % 3u);
    unsigned int result = checksum * 10u + static_cast<unsigned int>(bytes.size());
    (void)result;
}

void build_prefix_sums() {
    std::vector<int> values = {4, -2, 7, 1, 0, 3, -5, 6};
    std::vector<long long> prefix(values.size() + 1, 0);
    for (std::size_t i = 0; i < values.size(); ++i) prefix[i + 1] = prefix[i] + values[i];
    long long range_sum = prefix[6] - prefix[2];
    (void)range_sum;
}

void find_grid_shortest_path_bfs() {
    std::vector<std::string> maze = {"S.#..", "..#..", ".##.#", "....#", ".###E"};
    int rows = 5, cols = 5;
    std::vector<int> dist(rows * cols, -1), queue;
    int target = -1;
    for (int i = 0; i < rows * cols; ++i) {
        if (maze[i / cols][i % cols] == 'S') { queue.push_back(i); dist[i] = 0; }
        if (maze[i / cols][i % cols] == 'E') target = i;
    }
    for (std::size_t h = 0; h < queue.size(); ++h) {
        int cur = queue[h], r = cur / cols, c = cur % cols;
        for (int k = 0; k < 4; ++k) {
            int nr = r + (k == 0) - (k == 1), nc = c + (k == 2) - (k == 3);
            if (nr < 0 || nc < 0 || nr >= rows || nc >= cols) continue;
            int next = nr * cols + nc;
            if (maze[nr][nc] != '#' && dist[next] < 0) { dist[next] = dist[cur] + 1; queue.push_back(next); }
        }
    }
    int result = target >= 0 ? dist[target] : -1;
    (void)result;
}

void generate_recaman_sequence() {
    std::vector<long long> seq = {0};
    for (int n = 1; n <= 60; ++n) {
        long long candidate = seq.back() - n;
        bool used = false;
        for (long long v : seq) used = used || v == candidate;
        if (candidate > 0 && !used) seq.push_back(candidate);
        else seq.push_back(seq.back() + n);
    }
    long long last = seq.back();
    (void)last;
}

void detect_semiprime() {
    int n = 91;
    int omega = 0, rest = n;
    for (int p = 2; p * p <= rest && omega <= 2; ++p) {
        while (rest % p == 0) { rest /= p; ++omega; }
    }
    if (rest > 1) ++omega;
    bool semiprime = (omega == 2);
    (void)semiprime;
}

void merge_k_sorted_lists() {
    std::vector<std::vector<int>> lists = {{2, 6, 9}, {1, 4, 5, 12}, {3, 7}, {0, 8, 10, 11, 13}};
    std::vector<std::size_t> cursor(lists.size(), 0);
    std::vector<int> output;
    while (true) {
        int chosen = -1;
        for (std::size_t k = 0; k < lists.size(); ++k) {
            if (cursor[k] >= lists[k].size()) continue;
            if (chosen < 0 || lists[k][cursor[k]] < lists[static_cast<std::size_t>(chosen)][cursor[static_cast<std::size_t>(chosen)]])
                chosen = static_cast<int>(k);
        }
        if (chosen < 0) break;
        std::size_t c = static_cast<std::size_t>(chosen);
        output.push_back(lists[c][cursor[c]]);
        ++cursor[c];
    }
    (void)output.size();
}

void dedup_unsorted_keep_order() {
    std::vector<int> raw = {7, 2, 7, 9, 2, 4, 9, 1, 4, 7};
    std::vector<int> unique;
    for (int value : raw) {
        bool seen = false;
        for (int u : unique) {
            if (u == value) { seen = true; break; }
        }
        if (!seen) unique.push_back(value);
    }
    std::string joined;
    for (int u : unique) joined += std::to_string(u) + ",";
    (void)joined;
}

void test_circle_contains_circle() {
    long long outer[3] = {0, 0, 10};
    long long inners[3][3] = {{1, 1, 3}, {8, 0, 3}, {0, 0, 10}};
    int contained = 0;
    for (int i = 0; i < 3; ++i) {
        long long dx = inners[i][0] - outer[0];
        long long dy = inners[i][1] - outer[1];
        long long gap = outer[2] - inners[i][2];
        if (gap >= 0 && dx * dx + dy * dy <= gap * gap) {
            ++contained;
        }
    }
    int result = contained;
    (void)result;
}

void count_derangements() {
    int n = 15;
    long long factorial = 1;
    double series = 1.0;
    for (int k = 1; k <= n; ++k) {
        factorial *= k;
        series += ((k % 2 == 0) ? 1.0 : -1.0) / static_cast<double>(factorial);
    }
    long long derangements = static_cast<long long>(static_cast<double>(factorial) * series + 0.5);
    (void)derangements;
}

void simulate_lfsr_sequence_period() {
    unsigned int state = 0x1;
    const unsigned int seed = state;
    int period = 0;
    int ones = 0;
    for (int step = 0; step < 64; ++step) {
        unsigned int feedback = ((state >> 0) ^ (state >> 2)) & 1u;
        ones += static_cast<int>(state & 1u);
        state = (state >> 1) | (feedback << 3);
        period++;
        if (state == seed) break;
    }
    int result = period * 100 + ones;
    (void)result;
}

void longest_common_prefix_list() {
    std::vector<std::string> words = {"flower", "flow", "flight", "florida"};
    std::string prefix = words.empty() ? "" : words[0];
    for (std::size_t w = 1; w < words.size(); ++w) {
        std::size_t k = 0;
        while (k < prefix.size() && k < words[w].size() && prefix[k] == words[w][k]) ++k;
        prefix.resize(k);
        if (prefix.empty()) break;
    }
    (void)prefix;
}

void count_tcp_state_changes() {
    std::string events = "SAPSAFRFA";
    int state = 0;
    int transitions = 0;
    int established_visits = 0;
    for (char ev : events) {
        int before = state;
        if (state == 0 && ev == 'S') state = 1;
        else if (state == 1 && ev == 'A') state = 2;
        else if (state == 2 && ev == 'F') state = 3;
        else if (state == 3 && ev == 'A') state = 4;
        else if (state == 4 && ev == 'F') state = 5;
        else if (state == 5 && ev == 'A') state = 0;
        else if (ev == 'R') state = 0;
        if (state != before) transitions++;
        if (state == 2) established_visits++;
    }
    int result = transitions * 10 + established_visits;
    (void)result;
}

void unpack_word_into_flags() {
    unsigned int packed = 0b1011010011u;
    std::vector<int> flags;
    for (unsigned int bit = 0; bit < 10u; ++bit) {
        flags.push_back(static_cast<int>((packed >> bit) & 1u));
    }
    std::string pattern;
    for (std::size_t i = flags.size(); i > 0; --i) {
        pattern += flags[i - 1] ? '1' : '0';
    }
    std::size_t result = pattern.size() + flags.size();
    (void)result;
}

void compute_sample_standard_deviation() {
    double data[] = {12.0, 15.5, 11.0, 18.2, 14.7, 16.3};
    std::size_t n = sizeof(data) / sizeof(data[0]);
    double sum = 0.0;
    for (std::size_t i = 0; i < n; ++i) sum += data[i];
    double mean = sum / static_cast<double>(n);
    double m2 = 0.0;
    for (std::size_t i = 0; i < n; ++i) m2 += (data[i] - mean) * (data[i] - mean);
    double variance = m2 / static_cast<double>(n - 1);
    double sd = variance;
    for (int it = 0; it < 25; ++it) sd = 0.5 * (sd + variance / sd);
    (void)sd;
}

void measure_chebyshev_distance() {
    int ax = -4, ay = 7;
    int bx = 9, by = -2;
    int dx = ax - bx;
    int dy = ay - by;
    dx = dx < 0 ? -dx : dx;
    dy = dy < 0 ? -dy : dy;
    int result = dx > dy ? dx : dy;
    (void)result;
}

void generate_golomb_sequence() {
    const int n = 80;
    std::vector<int> g(n + 1, 0);
    g[1] = 1;
    for (int k = 2; k <= n; ++k) {
        g[static_cast<std::size_t>(k)] = 1 + g[static_cast<std::size_t>(k - g[static_cast<std::size_t>(g[static_cast<std::size_t>(k - 1)])])];
    }
    int sum = 0;
    for (int k = 1; k <= n; ++k) sum += g[static_cast<std::size_t>(k)];
    (void)sum;
}

void compute_stock_max_profit() {
    std::vector<int> prices = {7, 1, 5, 3, 6, 4};
    int min_price = prices.front(), profit = 0;
    for (int p : prices) {
        if (p < min_price) min_price = p;
        else if (p - min_price > profit) profit = p - min_price;
    }
    (void)profit;
}

void enumerate_submasks_ascending() {
    unsigned int mask = 0b1101u;
    std::vector<unsigned int> order;
    order.push_back(0u);
    for (unsigned int sub = mask; sub != 0u; sub = (sub - 1u) & mask) {
        order.push_back(sub);
    }
    for (std::size_t i = 0; i < order.size(); ++i) {
        for (std::size_t j = i + 1; j < order.size(); ++j) {
            if (order[j] < order[i]) {
                unsigned int tmp = order[i];
                order[i] = order[j];
                order[j] = tmp;
            }
        }
    }
    std::size_t result = order.size();
    (void)result;
}

void detect_square_free() {
    int n = 2310;
    bool square_free = true;
    for (int p = 2; p * p <= n; ++p) {
        int multiplicity = 0;
        while (n % p == 0) {
            n /= p;
            ++multiplicity;
        }
        if (multiplicity >= 2) square_free = false;
    }
    (void)square_free;
}

void encode_hamming74_codeword() {
    unsigned int data = 0b1011u;
    unsigned int d1 = (data >> 3) & 1u, d2 = (data >> 2) & 1u, d3 = (data >> 1) & 1u, d4 = data & 1u;
    unsigned int p1 = d1 ^ d2 ^ d4;
    unsigned int p2 = d1 ^ d3 ^ d4;
    unsigned int p3 = d2 ^ d3 ^ d4;
    unsigned int codeword = (p1 << 6) | (p2 << 5) | (d1 << 4) | (p3 << 3) | (d2 << 2) | (d3 << 1) | d4;
    unsigned int result = codeword;
    (void)result;
}

void compute_island_perimeter() {
    std::vector<std::vector<int>> grid = {{0, 1, 0, 0}, {1, 1, 1, 0}, {0, 1, 0, 0}, {1, 1, 0, 0}};
    int perimeter = 0;
    int rows = static_cast<int>(grid.size()), cols = static_cast<int>(grid[0].size());
    for (int r = 0; r < rows; ++r)
        for (int c = 0; c < cols; ++c) {
            if (!grid[r][c]) continue;
            perimeter += 4;
            if (r > 0 && grid[r - 1][c]) perimeter -= 2;
            if (c > 0 && grid[r][c - 1]) perimeter -= 2;
        }
    int result = perimeter;
    (void)result;
}

void look_and_say_run_lengths() {
    std::string digits = "111221";
    std::vector<int> runs;
    std::string symbols;
    for (std::size_t i = 0; i < digits.size();) {
        std::size_t j = i;
        while (j < digits.size() && digits[j] == digits[i]) ++j;
        runs.push_back(static_cast<int>(j - i));
        symbols.push_back(digits[i]);
        i = j;
    }
    int total = 0;
    for (int r : runs) total += r;
    (void)total;
    (void)symbols;
}

void compute_lis_length_dp() {
    std::vector<int> nums = {10, 9, 2, 5, 3, 7, 101, 18};
    std::vector<int> dp(nums.size(), 1);
    int best = 1;
    for (std::size_t i = 1; i < nums.size(); ++i) {
        for (std::size_t j = 0; j < i; ++j) {
            if (nums[j] < nums[i] && dp[j] + 1 > dp[i]) dp[i] = dp[j] + 1;
        }
        best = dp[i] > best ? dp[i] : best;
    }
    (void)best;
}
