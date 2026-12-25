# C++17, Data Structures & Algorithms — 2-Level Learning Curriculum

A structured, **2-Level C++17 Curriculum** (**197 files**) organized into **Level 1 (Foundations)** and **Level 2 (Advanced)**.

---

## [level1_foundations/](level1_foundations/) (109 C++17 Files)

| Folder | Files | Focus |
|---|---|---|
| [01_cpp_fundamentals/](level1_foundations/01_cpp_fundamentals/) | 16 | Syntax, `iomanip` formatting, stream parsing, file I/O, timestamps, pointers/RAII, OOP, templates, C++17 `optional`/`variant`, Python/Java bridges |
| [02_core_dsa_tracks/](level1_foundations/02_core_dsa_tracks/) | 80 | Tracks `A`–`H`: pointers, associative containers, adaptors, prefix/suffix, recursion/backtracking, two pointers/sliding windows, bitmasks, sorting |
| [03_math_and_recursion/](level1_foundations/03_math_and_recursion/) | 13 | Statistics, time/base conversions, geometry, prefix/GCD/LCM/Sieve/checksums, recursion & combinations |

---

## [level2_advanced/](level2_advanced/) (88 C++17 Files)

| Folder | Files | Focus |
|---|---|---|
| [01_data_structures_deep_dive/](level2_advanced/01_data_structures_deep_dive/) | 18 | Custom linear structures (`I`), hash/BST/heap/Sparse Table/Segment Tree (`J`), STL mastery (`K`), Trie & Union-Find (`L`) |
| [02_advanced_algorithms/](level2_advanced/02_advanced_algorithms/) | 14 | BFS/DFS/Dijkstra/TopoSort (`P`), DP Knapsack/LIS/Edit Distance (`Q`), Greedy intervals (`R`), Max Flow/Matching/Floyd-Warshall (`ZC`) |
| [03_patterns_and_cp_drills/](level2_advanced/03_patterns_and_cp_drills/) | 42 | Reusable Core Patterns (`PA`–`PD`, 12 files) + Competitive Programming Drills (`S`–`X`, `ZD`–`ZE`, 30 files) |
| [04_system_design_and_concurrency/](level2_advanced/04_system_design_and_concurrency/) | 8 | LRU cache, Observer, FSM, Strategy (`Y`), Mutex/Condition-Variable/Atomic/`std::async` concurrency (`Z`) |
| [05_specialized_systems/](level2_advanced/05_specialized_systems/) | 6 | Signal filtering/spikes, stride segmentation, posture hysteresis (`ZA`), dwell selector, torque limiter, obstacle avoidance (`ZB`) |

---

## Build & Run

Requires a **C++17** compiler (`g++`, `clang++`, or `MSVC`):

```bash
g++ -std=c++17 -O2 -Wall -Wextra level1_foundations/01_cpp_fundamentals/01_syntax_and_io/00_01_syntax_and_functions.cpp -o app
./app
```

---

## License

Licensed under the **Apache License**. See [LICENSE](LICENSE).
