#include <bits/stdc++.h>
#include <thread>
using namespace std;

// Engine B for Erdos #1204: Completely independent dynamic MRV (Minimum Remaining Values)
// branch-and-bound solver (no fixed prime order, no 16-bit LUT, direct bit scanning,
// chooses the unsatisfied prime with the fewest feasible residue classes at every node!).

static const int MAXW = 48;
static const int L_MAX = MAXW * 64;
struct Bits { uint64_t w[MAXW]; };

static inline void eval_direct(const Bits& b, int K, int& sum_k, int& sum_km1, int& kth) {
    int rem = K, tot = 0, last = L_MAX;
    for (int wi = 0; wi < MAXW; ++wi) {
        uint64_t x = b.w[wi];
        int base = wi << 6;
        while (x && rem > 0) {
            int tz = __builtin_ctzll(x);
            x &= x - 1;
            last = base + tz;
            tot += last;
            rem--;
        }
        if (rem == 0) { sum_k = tot; sum_km1 = tot - last; kth = last; return; }
    }
    sum_k = tot + rem * L_MAX;
    sum_km1 = sum_k - L_MAX;
    kth = L_MAX;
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

struct SolverB {
    int K, np, ub;
    vector<int> primes;
    vector<vector<Bits>> kill_m, hit_m;
    bool found_better = false;
    uint64_t nodes = 0;

    void init(int k, int target_ub) {
        K = k; ub = target_ub;
        primes = primes_up_to(k); np = (int)primes.size();
        kill_m.assign(np, {}); hit_m.assign(np, {});
        for (int pi = 0; pi < np; ++pi) {
            int p = primes[pi];
            kill_m[pi].resize(p); hit_m[pi].resize(p);
            for (int r = 1; r < p; ++r) {
                for (int wi = 0; wi < MAXW; ++wi) { kill_m[pi][r].w[wi] = ~0ULL; hit_m[pi][r].w[wi] = 0ULL; }
                for (int x = r; x < L_MAX; x += p) {
                    kill_m[pi][r].w[x >> 6] &= ~(1ULL << (x & 63));
                    hit_m[pi][r].w[x >> 6] |= (1ULL << (x & 63));
                }
            }
        }
    }

    static inline bool empty_to(const Bits& a, const Bits& h, int max_x) {
        int fw = max_x >> 6;
        for (int wi = 0; wi < fw; ++wi) if (a.w[wi] & h.w[wi]) return false;
        int rb = max_x & 63;
        uint64_t mask = (rb == 63) ? ~0ULL : ((1ULL << (rb + 1)) - 1ULL);
        return (a.w[fw] & h.w[fw] & mask) == 0ULL;
    }

    // Dynamic MRV DFS: prove NO admissible k-set has sum < ub!
    void dfs(uint64_t todo_mask, const Bits& alive) {
        if (found_better) return;
        nodes++;
        int sk, skm1, kth;
        eval_direct(alive, K, sk, skm1, kth);
        if (sk >= ub) return;

        int max_x = (ub - 1) - skm1;
        bool can_skip = (max_x < L_MAX);
        if (max_x >= L_MAX) max_x = L_MAX - 1;

        // Pick unsatisfied prime with MINIMUM number of feasible residues (MRV!),
        // removing any prime that is already free on [0..max_x]!
        int best_pi = -1;
        int best_cnt = 1e9;
        vector<pair<int,int>> best_opts;
        uint64_t next_todo = todo_mask;
        Bits tmp;

        uint64_t m = todo_mask;
        while (m) {
            int pi = __builtin_ctzll(m);
            m &= m - 1;
            int p = primes[pi];
            if (can_skip) {
                bool free_ok = false;
                for (int r = 1; r < p; ++r) {
                    if (empty_to(alive, hit_m[pi][r], max_x)) { free_ok = true; break; }
                }
                if (free_ok) { next_todo &= ~(1ULL << pi); continue; }
            }
            // Count feasible residues for this prime (only evaluate full MRV for small primes or first few unsatisfied)
            vector<pair<int,int>> opts;
            for (int r = 1; r < p; ++r) {
                for (int wi = 0; wi < MAXW; ++wi) tmp.w[wi] = alive.w[wi] & kill_m[pi][r].w[wi];
                int nsk, nskm1, nkth;
                eval_direct(tmp, K, nsk, nskm1, nkth);
                if (nsk < ub) opts.push_back({nsk, r});
            }
            if (opts.empty()) return; // dead end!
            if ((int)opts.size() < best_cnt) {
                best_cnt = (int)opts.size();
                best_pi = pi;
                best_opts.swap(opts);
                if (best_cnt == 1) break; // forced unit propagation!
            }
            // Cap MRV scan to first 6 unsatisfied primes for speed!
            if (best_pi != -1 && pi > best_pi + 5) break;
        }

        if (best_pi == -1) {
            // All primes satisfied and sk < ub!
            if (kth < L_MAX) found_better = true;
            return;
        }
        next_todo &= ~(1ULL << best_pi);
        sort(best_opts.begin(), best_opts.end());
        for (auto &op : best_opts) {
            int r = op.second;
            for (int wi = 0; wi < MAXW; ++wi) tmp.w[wi] = alive.w[wi] & kill_m[best_pi][r].w[wi];
            dfs(next_todo, tmp);
            if (found_better) return;
        }
    }

    bool verify_no_smaller() {
        Bits all; for (int wi = 0; wi < MAXW; ++wi) all.w[wi] = ~0ULL;
        uint64_t todo = (np == 64) ? ~0ULL : ((1ULL << np) - 1ULL);
        dfs(todo, all);
        return !found_better;
    }
};

int main(int argc, char** argv) {
    string in_file = (argc >= 2) ? argv[1] : "exact_a_1204.txt";
    struct Entry { int k, sum, diam; vector<int> tup; };
    vector<Entry> entries;
    ifstream f(in_file); string line;
    while (getline(f, line)) {
        if (line.empty()) continue;
        stringstream ss(line); string sk, ssum, sd, stup;
        getline(ss, sk, char(124)); getline(ss, ssum, char(124)); getline(ss, sd, char(124)); getline(ss, stup);
        Entry e{stoi(sk), stoi(ssum), stoi(sd), {}};
        stringstream st(stup); string tok;
        while (getline(st, tok, char(44))) if (!tok.empty()) e.tup.push_back(stoi(tok));
        entries.push_back(e);
    }

    auto t0 = chrono::steady_clock::now();
    atomic<int> idx_a((int)entries.size() - 1);
    atomic<int> fails(0);
    auto worker = [&](int tid) {
        while (true) {
            int i = idx_a.fetch_sub(1);
            if (i < 0) break;
            auto &e = entries[i];
            // 1. Independently verify witness tuple is admissible & sums to e.sum
            int s = 0; for (int v : e.tup) s += v;
            if (s != e.sum || (int)e.tup.size() != e.k) { fails++; continue; }
            for (int p : primes_up_to(e.k)) {
                vector<uint8_t> seen(p, 0); int cnt = 0;
                for (int v : e.tup) if (!seen[v % p]) { seen[v % p] = 1; cnt++; }
                if (cnt == p) { fails++; break; }
            }
            // 2. Independently prove NO admissible k-tuple has sum < e.sum via MRV SolverB!
            SolverB sb; sb.init(e.k, e.sum);
            if (!sb.verify_no_smaller()) fails++;
        }
    };
    vector<thread> ts;
    for (int t = 0; t < 4; ++t) ts.emplace_back(worker, t);
    for (auto &t : ts) t.join();
    double sec = chrono::duration<double>(chrono::steady_clock::now() - t0).count();
    cout << "ENGINE_B_MRV verified=" << entries.size() << " fails=" << fails.load()
         << " total_time=" << fixed << setprecision(2) << sec << "s\n";
    return fails.load() == 0 ? 0 : 1;
}
