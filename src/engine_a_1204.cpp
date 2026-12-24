#include <bits/stdc++.h>
#include <thread>
using namespace std;

// Engine A for Erdos #1204: Exact bitset branch-and-bound in ASCENDING prime order
// with 16-bit LUT sum evaluation and exact max-element truncation bound.

static const int MAXW = 48; // 48 * 64 = 3072 integers (massive headroom up to k=250+)
static const int L_MAX = MAXW * 64;

struct Bitset { uint64_t w[MAXW]; };

static uint8_t pop16[65536];
static uint32_t sum16[65536];

static void init_tables() {
    for (int m = 0; m < 65536; ++m) {
        pop16[m] = (uint8_t)__builtin_popcount(m);
        uint32_t s = 0;
        for (int b = 0; b < 16; ++b) if ((m >> b) & 1) s += b;
        sum16[m] = s;
    }
}

static inline void eval_first_k(const Bitset& bs, int k, int& out_sum_k, int& out_sum_km1, int& out_kth) {
    int rem = k, total = 0, last_pos = L_MAX;
    for (int wi = 0; wi < MAXW; ++wi) {
        uint64_t word = bs.w[wi];
        int pc = __builtin_popcountll(word);
        if (pc < rem) {
            int base = wi << 6;
            uint16_t a = (uint16_t)word, b = (uint16_t)(word >> 16), c = (uint16_t)(word >> 32), d = (uint16_t)(word >> 48);
            total += sum16[a] + pop16[a] * base + sum16[b] + pop16[b] * (base + 16)
                   + sum16[c] + pop16[c] * (base + 32) + sum16[d] + pop16[d] * (base + 48);
            rem -= pc;
        } else {
            int base = wi << 6;
            while (rem > 0) {
                int tz = __builtin_ctzll(word);
                word &= word - 1;
                last_pos = base + tz;
                total += last_pos;
                rem--;
            }
            out_sum_k = total; out_sum_km1 = total - last_pos; out_kth = last_pos;
            return;
        }
    }
    out_sum_k = total + rem * L_MAX;
    out_sum_km1 = out_sum_k - L_MAX;
    out_kth = L_MAX;
}

static vector<int> primes_up_to(int N) {
    vector<int> ps;
    for (int p = 2; p <= N; ++p) {
        bool ok = true;
        for (int d = 2; d * d <= p; ++d) if (p % d == 0) { ok = false; break; }
        if (ok) ps.push_back(p);
    }
    return ps;
}

struct SolverA {
    int K, np, best_sum;
    vector<int> primes, best_tuple;
    vector<vector<Bitset>> kill_mask, hit_mask;
    uint64_t nodes = 0;

    void init(int k) {
        K = k; primes = primes_up_to(k); np = (int)primes.size();
        kill_mask.assign(np, {}); hit_mask.assign(np, {});
        for (int pi = 0; pi < np; ++pi) {
            int p = primes[pi];
            kill_mask[pi].resize(p); hit_mask[pi].resize(p);
            for (int r = 1; r < p; ++r) {
                for (int wi = 0; wi < MAXW; ++wi) { kill_mask[pi][r].w[wi] = ~0ULL; hit_mask[pi][r].w[wi] = 0ULL; }
                for (int x = r; x < L_MAX; x += p) {
                    kill_mask[pi][r].w[x >> 6] &= ~(1ULL << (x & 63));
                    hit_mask[pi][r].w[x >> 6] |= (1ULL << (x & 63));
                }
            }
        }
        // Greedy admissible prefix initial UB
        vector<int> g = {0};
        for (int x = 1; (int)g.size() < K; ++x) {
            bool ok = true;
            for (int p : primes) {
                bool seen[256] = {false}; int cnt = 0;
                for (int v : g) { int r = v % p; if (!seen[r]) { seen[r] = true; cnt++; } }
                if (!seen[x % p]) cnt++;
                if (cnt == p) { ok = false; break; }
            }
            if (ok) g.push_back(x);
        }
        best_sum = 0; for (int v : g) best_sum += v;
        best_tuple = g;
    }

    static inline bool is_empty_up_to(const Bitset& bs, const Bitset& hm, int max_x) {
        int full_w = max_x >> 6;
        for (int wi = 0; wi < full_w; ++wi) if (bs.w[wi] & hm.w[wi]) return false;
        int rem_b = max_x & 63;
        uint64_t tail = (rem_b == 63) ? ~0ULL : ((1ULL << (rem_b + 1)) - 1ULL);
        return (bs.w[full_w] & hm.w[full_w] & tail) == 0ULL;
    }

    void extract_tuple(const Bitset& bs, vector<int>& out) {
        out.clear();
        for (int wi = 0; wi < MAXW && (int)out.size() < K; ++wi) {
            uint64_t word = bs.w[wi]; int base = wi << 6;
            while (word && (int)out.size() < K) {
                int tz = __builtin_ctzll(word); word &= word - 1;
                out.push_back(base + tz);
            }
        }
    }

    void dfs(int pi, const Bitset& alive) {
        nodes++;
        int sk, skm1, kth;
        eval_first_k(alive, K, sk, skm1, kth);
        if (sk >= best_sum) return;

        int max_x = (best_sum - 1) - skm1;
        bool can_skip = (max_x < L_MAX);
        if (max_x >= L_MAX) max_x = L_MAX - 1;

        while (pi < np && can_skip) {
            int p = primes[pi];
            bool free_ok = false;
            for (int r = 1; r < p; ++r) {
                if (is_empty_up_to(alive, hit_mask[pi][r], max_x)) { free_ok = true; break; }
            }
            if (!free_ok) break;
            pi++;
        }
        if (pi == np) {
            if (sk < best_sum && kth < L_MAX) { best_sum = sk; extract_tuple(alive, best_tuple); }
            return;
        }
        int p = primes[pi];
        pair<int,int> opts[256]; int no = 0;
        Bitset tmp;
        for (int r = 1; r < p; ++r) {
            for (int wi = 0; wi < MAXW; ++wi) tmp.w[wi] = alive.w[wi] & kill_mask[pi][r].w[wi];
            int nsk, nskm1, nkth;
            eval_first_k(tmp, K, nsk, nskm1, nkth);
            if (nsk < best_sum) opts[no++] = {nsk, r};
        }
        sort(opts, opts + no);
        for (int i = 0; i < no; ++i) {
            if (opts[i].first >= best_sum) break;
            int r = opts[i].second;
            for (int wi = 0; wi < MAXW; ++wi) tmp.w[wi] = alive.w[wi] & kill_mask[pi][r].w[wi];
            dfs(pi + 1, tmp);
        }
    }

    void solve() {
        Bitset all; for (int wi = 0; wi < MAXW; ++wi) all.w[wi] = ~0ULL;
        dfs(0, all);
    }
};

int main(int argc, char** argv) {
    init_tables();
    int k_lo = (argc >= 2) ? stoi(argv[1]) : 90;
    int k_hi = (argc >= 3) ? stoi(argv[2]) : 200;
    string out_file = (argc >= 4) ? argv[3] : "exact_a_1204.txt";

    int total_k = k_hi - k_lo + 1;
    vector<int> sums(total_k), diams(total_k);
    vector<uint64_t> nodes_v(total_k);
    vector<vector<int>> tuples(total_k);

    atomic<int> next_k(k_hi); // Largest k first for load balancing!
    auto worker = [&](int tid) {
        while (true) {
            int k = next_k.fetch_sub(1);
            if (k < k_lo) break;
            SolverA s; s.init(k); s.solve();
            int idx = k - k_lo;
            sums[idx] = s.best_sum;
            diams[idx] = s.best_tuple.back();
            nodes_v[idx] = s.nodes;
            tuples[idx] = s.best_tuple;
        }
    };
    auto t0 = chrono::steady_clock::now();
    vector<thread> ts;
    for (int t = 0; t < 4; ++t) ts.emplace_back(worker, t);
    for (auto &t : ts) t.join();
    double sec = chrono::duration<double>(chrono::steady_clock::now() - t0).count();

    ofstream of(out_file);
    for (int k = k_lo; k <= k_hi; ++k) {
        int idx = k - k_lo;
        of << k << "|" << sums[idx] << "|" << diams[idx] << "|";
        for (size_t i = 0; i < tuples[idx].size(); ++i) { if (i) of << ","; of << tuples[idx][i]; }
        of << "\n";
    }
    cout << "ENGINE_A k=" << k_lo << ".." << k_hi << " total_time=" << fixed << setprecision(2) << sec << "s\n";
    for (int k : {92, 93, 100, 110, 121, 130, 140, 150, 160, 170, 180, 190, 200}) {
        if (k >= k_lo && k <= k_hi) {
            int idx = k - k_lo;
            cout << "  k=" << k << " S(k)=" << sums[idx] << " diam=" << diams[idx] << " nodes=" << nodes_v[idx] << "\n";
        }
    }
    return 0;
}
