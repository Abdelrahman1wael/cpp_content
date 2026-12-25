# CerebraCare: C++17, Data Structures & Patterns for Cerebral Palsy

A clean, **8-Tier C++17 Curriculum** (**197 files**) unified around **CerebraCare** — modeling Cerebral Palsy clinical workflows from patient intake and assistive devices to gait/EMG signal processing, robotics, and concurrent telemetry systems.

---

## Repository Structure (8 Tiers — 197 C++17 Files)

| Tier | Folder | Files | Focus & Cerebral Palsy Application |
|---|---|---|---|
| **01** | [01_cpp_fundamentals/](01_cpp_fundamentals/) | 16 | Syntax, `iomanip` clinical tables, streams, file logs, pointers/RAII, OOP devices, templates, C++17 `optional`/`variant`, Python/Java bridges |
| **02** | [02_core_dsa_tracks/](02_core_dsa_tracks/) | 80 | Tracks `A`–`H`: pointers, associative containers, adaptors, prefix/suffix, recursion/backtracking, two pointers/sliding windows, bitmasks, sorting |
| **03** | [03_data_structures_deep_dive/](03_data_structures_deep_dive/) | 18 | Custom linear structures (`I`), hash/BST/heap/Sparse Table/Segment Tree (`J`), STL mastery (`K`), Trie & Union-Find (`L`) |
| **04** | [04_clinical_math_and_recursion/](04_clinical_math_and_recursion/) | 13 | Gait cadence stats & Robinson Symmetry Index (`M`), prefix/GCD/LCM/Sieve/checksums (`N`), recursion & exercise combos (`O`) |
| **05** | [05_advanced_algorithms/](05_advanced_algorithms/) | 14 | Clinic routing BFS/DFS/Dijkstra/TopoSort (`P`), DP Knapsack/LIS/Edit Distance (`Q`), Greedy intervals (`R`), Max Flow/Matching/Floyd-Warshall (`ZC`) |
| **06** | [06_patterns_and_cp_drills/](06_patterns_and_cp_drills/) | 42 | **Core Patterns (`01_core_patterns/` `PA`–`PD`, 12 files)** + **Codeforces Pattern Drills (`02_cf_pattern_drills/` `S`–`X`, `ZD`–`ZE`, 30 files)** |
| **07** | [07_system_design_and_concurrency/](07_system_design_and_concurrency/) | 8 | LRU cache, Observer alerts, Session FSM, Strategy scoring (`Y`), Mutex/Condition-Variable/Atomic/`std::async` telemetry (`Z`) |
| **08** | [08_specialized_cp_systems/](08_specialized_cp_systems/) | 6 | EMG filtering & spike detection, stride segmentation, posture hysteresis (`ZA`), AAC eye-gaze, exoskeleton torque limiter, wheelchair obstacle avoidance (`ZB`) |

---

## Build & Run

Requires a **C++17** compiler (`g++`, `clang++`, or `MSVC`):

```bash
g++ -std=c++17 -O2 -Wall -Wextra 01_cpp_fundamentals/01_syntax_and_io/00_01_syntax_and_functions.cpp -o app
./app
```

---

## License

Licensed under the **Apache License**. See [LICENSE](LICENSE).
