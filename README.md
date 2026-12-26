# Erdős Problem #1204 — Independent Dual-Engine Confirmation of Exact Minimal Admissible Tuple Sums $S(k) = k B(k)$ for $90 \le k \le 180$

## Problem Statement & Scope

For each integer $k \ge 1$, an **admissible $k$-tuple** is a set $A = \{a_1 < a_2 < \dots < a_k\} \subset \mathbb{Z}_{\ge 0}$ that does not cover all residue classes modulo any prime $p$ (equivalently, $|A \bmod p| < p$ for every prime $p \le k$). Let
$$S(k) = \min_{A \text{ admissible, } |A|=k} \sum_{i=1}^k a_i, \qquad B(k) = \frac{S(k)}{k}.$$
Erdős Problem #1204 asks for the exact asymptotic behavior of $B(k)$ as $k \to \infty$.

**Independent confirmation (not new values):** **Víctor Uceda Uceda's table (23 December 2026)** already established exact values of $S(k)$ through **$k = 234$**. This repository provides an **independent dual-engine confirmation** of all 91 exact values for $90 \le k \le 180$:
- **Exact confirmation of `backlands420/erdos-1204-min-mean` ($90 \le k \le 121$):** Matches all 21 dual-verified values ($90 \le k \le 110$, including the exact greedy-optimality break at $k = 93$, where $S(93) = 22{,}474 < G(93) = 22{,}480$) and all 11 values for $111 \le k \le 121$ (e.g., $S(121) = 39{,}926$, diameter $720$).
- **Independent dual-engine confirmation of Víctor Uceda Uceda's 23 December table up to $k = 180$ ($122 \le k \le 180$):** Independently confirms all 59 exact values up to **$S(180) = 95{,}534$** ($B(180) = 530.7444\dots$, diameter $a_{180} = 1{,}140$), confirming that the greedy admissible sequence (OEIS [A135311](https://oeis.org/A135311)) is strictly suboptimal for all $88$ consecutive integers $93 \le k \le 180$, with the exact sum gap $G(k) - S(k)$ growing from $6$ at $k = 93$ to **$1{,}222$ at $k = 180$**. None of $122 \le k \le 180$ are claimed as new.

> **Scope note:** This is a finite independent dual-engine confirmation package ($90 \le k \le 180$) of previously established exact values (Víctor Uceda Uceda's 23 December table already reaches $k = 234$). It does not resolve the asymptotic conjecture of Erdős Problem #1204 as $k \to \infty$.

## Prior Work & Credits

- **Víctor Uceda Uceda (23 December 2026):** Established the exact table of minimal admissible tuple sums $S(k)$ extending through **$k = 234$**; our runs for $90 \le k \le 180$ provide an independent dual-engine confirmation of that table up to $k = 180$.
- **`backlands420/erdos-1204-min-mean` (Dec 2026):** Dual-verified exact values $1 \le k \le 110$, single-engine exact values $111 \le k \le 121$, and first proved that greedy fails at $k = 93$.
- **`davidbp87-droid` (Dec 2026):** Heuristic upper bounds on $B(k)$ for $235 \le k \le 400$.
- **EPAD Working Report (July 2026):** Established exact values through $k = 22$ and analyzed the greedy admissible sequence.
- **OEIS A135311:** Greedy admissible sequence starting at $0$ (matches optimal $S(k)$ for $1 \le k \le 92$, first beaten at $k = 93$).

## Dual Independent Exact Verification

Without loss of generality, any minimal-sum admissible $k$-tuple satisfies $a_1 = 0$, so its omitted residue class $r_p$ modulo each prime $p \le k$ lies in $\{1, \dots, p-1\}$. Every value $90 \le k \le 180$ is independently confirmed exact by **two completely independent C++ bitset branch-and-bound engines** (both operating over $[0, 3071]$ with exact truncation guard $\max_x = (\mathrm{UB} - 1) - \sum_{i=1}^{k-1} a_i^{(\text{alive})} < 3072$):

1. **Engine A (`src/engine_a_1204.cpp`):** Fixed ascending prime order $p = 2, 3, 5, \dots$, 16-bit lookup-table (`pop16`/`sum16`) prefix-sum evaluation, exact `max_x` free-prime skipping, and best-first residue ordering. Computes and archives all 91 exact optimal tuples for $90 \le k \le 180$ in **20.12 s** (4 threads; $k = 180$ visits $2{,}926{,}710$ nodes).
2. **Engine B (`src/engine_b_1204.cpp`):** Completely independent dynamic **Minimum Remaining Values (MRV)** verifier — no fixed prime order, no lookup tables, direct bit scanning (`__builtin_ctzll`), selecting at every node the unsatisfied prime with the fewest feasible residue classes and applying unit propagation. Independently checks admissibility of every witness and proves **no** admissible $k$-tuple has sum $< S(k)$ for all 91 values (`verified=91 fails=0` in **142.41 s**, 4 threads).

## Independently Confirmed Exact Table ($111 \le k \le 180$)

*(Independent dual-engine confirmation of Víctor Uceda Uceda's 23 December 2026 exact table, which extends to $k = 234$.)*

| $k$ | Exact $S(k)$ | $B(k) = S(k)/k$ | Diameter $a_k$ | Greedy $G(k)$ | Savings $G(k)-S(k)$ | $B(k)/(k \ln k)$ |
|---:|---:|---:|---:|---:|---:|---:|
| 111 | 33,148 | 298.6306 | 646 | 33,214 | 66 | 0.571260 |
| 112 | 33,796 | 301.7500 | 648 | 33,870 | 74 | 0.570986 |
| 113 | 34,450 | 304.8673 | 654 | 34,530 | 80 | 0.570704 |
| 114 | 35,108 | 307.9649 | 658 | 35,202 | 94 | 0.570383 |
| 115 | 35,768 | 311.0261 | 660 | 35,882 | 114 | 0.569992 |
| 116 | 36,438 | 314.1207 | 670 | 36,568 | 130 | 0.569661 |
| 117 | 37,116 | 317.2308 | 678 | 37,270 | 154 | 0.569356 |
| 118 | 37,800 | 320.3390 | 684 | 37,978 | 178 | 0.569046 |
| 119 | 38,500 | 323.5294 | 700 | 38,700 | 200 | 0.568877 |
| 120 | 39,206 | 326.7167 | 706 | 39,426 | 220 | 0.568698 |
| 121 | 39,926 | 329.9669 | 720 | 40,158 | 232 | 0.568624 |
| 122 | 40,650 | 333.1967 | 724 | 40,898 | 248 | 0.568507 |
| 123 | 41,380 | 336.4228 | 730 | 41,644 | 264 | 0.568379 |
| 124 | 42,124 | 339.7097 | 744 | 42,400 | 276 | 0.568347 |
| 125 | 42,878 | 343.0240 | 754 | 43,158 | 280 | 0.568354 |
| 126 | 43,634 | 346.3016 | 756 | 43,920 | 286 | 0.568293 |
| 127 | 44,394 | 349.5591 | 760 | 44,696 | 302 | 0.568193 |
| 128 | 45,168 | 352.8750 | 774 | 45,478 | 310 | 0.568182 |
| 129 | 45,948 | 356.1860 | 780 | 46,276 | 328 | 0.568156 |
| 130 | 46,744 | 359.5692 | 796 | 47,076 | 332 | 0.568238 |
| 131 | 47,542 | 362.9160 | 798 | 47,888 | 346 | 0.568254 |
| 132 | 48,348 | 366.2727 | 794 | 48,706 | 358 | 0.568279 |
| 133 | 49,152 | 369.5639 | 804 | 49,534 | 382 | 0.568196 |
| 134 | 49,958 | 372.8209 | 806 | 50,376 | 418 | 0.568056 |
| 135 | 50,770 | 376.0741 | 812 | 51,224 | 454 | 0.567906 |
| 136 | 51,592 | 379.3529 | 822 | 52,082 | 490 | 0.567791 |
| 137 | 52,428 | 382.6861 | 836 | 52,942 | 514 | 0.567752 |
| 138 | 53,270 | 386.0145 | 842 | 53,812 | 542 | 0.567701 |
| 139 | 54,122 | 389.3669 | 852 | 54,688 | 566 | 0.567680 |
| 140 | 54,976 | 392.6857 | 854 | 55,570 | 594 | 0.567604 |
| 141 | 55,840 | 396.0284 | 864 | 56,458 | 618 | 0.567559 |
| 142 | 56,710 | 399.3662 | 870 | 57,348 | 638 | 0.567501 |
| 143 | 57,586 | 402.6993 | 876 | 58,248 | 662 | 0.567432 |
| 144 | 58,470 | 406.0417 | 884 | 59,160 | 690 | 0.567372 |
| 145 | 59,364 | 409.4069 | 894 | 60,086 | 722 | 0.567339 |
| 146 | 60,270 | 412.8082 | 906 | 61,016 | 746 | 0.567351 |
| 147 | 61,190 | 416.2585 | 920 | 61,952 | 762 | 0.567424 |
| 148 | 62,114 | 419.6892 | 924 | 62,890 | 776 | 0.567464 |
| 149 | 63,044 | 423.1141 | 930 | 63,850 | 806 | 0.567490 |
| 150 | 63,976 | 426.5067 | 932 | 64,816 | 840 | 0.567469 |
| 151 | 64,926 | 429.9735 | 950 | 65,784 | 858 | 0.567540 |
| 152 | 65,880 | 433.4211 | 954 | 66,756 | 876 | 0.567580 |
| 153 | 66,840 | 436.8627 | 960 | 67,736 | 896 | 0.567607 |
| 154 | 67,802 | 440.2727 | 962 | 68,722 | 920 | 0.567588 |
| 155 | 68,768 | 443.6645 | 966 | 69,714 | 946 | 0.567541 |
| 156 | 69,742 | 447.0641 | 974 | 70,710 | 968 | 0.567500 |
| 157 | 70,728 | 450.4968 | 986 | 71,708 | 980 | 0.567497 |
| 158 | 71,718 | 453.9114 | 990 | 72,716 | 998 | 0.567467 |
| 159 | 72,710 | 457.2956 | 992 | 73,736 | 1,026 | 0.567395 |
| 160 | 73,712 | 460.7000 | 1002 | 74,758 | 1,046 | 0.567345 |
| 161 | 74,726 | 464.1366 | 1014 | 75,784 | 1,058 | 0.567331 |
| 162 | 75,742 | 467.5432 | 1016 | 76,836 | 1,094 | 0.567276 |
| 163 | 76,788 | 471.0920 | 1046 | 77,892 | 1,104 | 0.567388 |
| 164 | 77,838 | 474.6220 | 1050 | 78,950 | 1,112 | 0.567473 |
| 165 | 78,890 | 478.1212 | 1052 | 80,012 | 1,122 | 0.567516 |
| 166 | 79,946 | 481.6024 | 1056 | 81,080 | 1,134 | 0.567533 |
| 167 | 81,010 | 485.0898 | 1064 | 82,150 | 1,140 | 0.567552 |
| 168 | 82,086 | 488.6071 | 1076 | 83,226 | 1,140 | 0.567603 |
| 169 | 83,166 | 492.1065 | 1080 | 84,308 | 1,142 | 0.567628 |
| 170 | 84,278 | 495.7529 | 1112 | 85,394 | 1,116 | 0.567817 |
| 171 | 85,394 | 499.3801 | 1116 | 86,504 | 1,110 | 0.567978 |
| 172 | 86,516 | 503.0000 | 1122 | 87,622 | 1,106 | 0.568125 |
| 173 | 87,646 | 506.6243 | 1130 | 88,744 | 1,098 | 0.568271 |
| 174 | 88,780 | 510.2299 | 1134 | 89,872 | 1,092 | 0.568390 |
| 175 | 89,896 | 513.6914 | 1110 | 91,008 | 1,112 | 0.568345 |
| 176 | 91,012 | 517.1136 | 1116 | 92,148 | 1,136 | 0.568254 |
| 177 | 92,134 | 520.5311 | 1122 | 93,290 | 1,156 | 0.568155 |
| 178 | 93,260 | 523.9326 | 1126 | 94,438 | 1,178 | 0.568036 |
| 179 | 94,394 | 527.3408 | 1134 | 95,590 | 1,196 | 0.567923 |
| 180 | 95,534 | 530.7444 | 1140 | 96,756 | 1,222 | 0.567804 |

*(Full witness tuples for all $91$ values $90 \le k \le 180$ are archived in `data/exact_90_180.txt`; SHA-256: `0a1f22d28941037a05450620244ef7f56250c9671f08a19beda4347cc9a9ce40`.)*

## Reproducing & Verifying

### Fast Deterministic Verification (< 1 second, Python stdlib only)
```bash
python3 verify.py
python3 verify.py --self-test
```

### Rebuilding Both Independent C++ Exact Engines
```bash
g++ -O3 -march=native -pthread src/engine_a_1204.cpp -o engine_a_1204
g++ -O3 -march=native -pthread src/engine_b_1204.cpp -o engine_b_1204
./engine_a_1204 90 180 exact_check.txt
./engine_b_1204 exact_check.txt
```
