# Competitive Programming

Archive of my competitive programming solutions, notes, and reusable patterns.

This repository is primarily used to keep accepted solutions organized by platform and difficulty, while also documenting the main ideas, algorithms, and complexity behind each problem.

## Current Focus

- USACO Silver
- Graph traversal
- Connected components
- DSU / Union-Find
- Binary search
- Shortest paths
- Dynamic programming

## Repository Structure

```text
Competitive-Programming_GTV/
├── USACO/
│   └── silver/
│       └── connecting_two_barns.cpp
└── README.md
```

More platforms and sections will be added as the archive grows, including:

- CSES
- Codeforces
- Kattis
- DMOJ
- ICPC practice
- Reusable templates
- Topic / pattern notes

## Solutions

### USACO

#### Silver

| Problem | Main Topics | Complexity | Solution |
| --- | --- | --- | --- |
| Connecting Two Barns | Connected Components, Binary Search | O(N log N + M) | [Code](USACO/silver/connecting_two_barns.cpp) |

## Solution Style

Each solution is intended to keep a short header describing:

- Problem name and link
- Platform and level
- Main topic / pattern
- Time complexity
- Key idea

Example:

```cpp
/*
Problem: Connecting Two Barns
Platform: USACO
Level: Silver
Topic: Connected Components, Binary Search
Complexity: O(N log N + M)

Key idea:
Compress the graph into connected components.
Try C1 -> C -> CN for every intermediate component C.
*/
```

## Organization Convention

Solutions are stored by platform first, then by contest level or section.

```text
USACO/<level>/<problem_name>.cpp
CSES/<section>/<problem_name>.cpp
Codeforces/<contest_or_practice>/<problem_name>.cpp
Kattis/<problem_name>.cpp
DMOJ/<problem_name>.cpp
ICPC/<contest_or_region>/<problem_name>.cpp
```

File names use `snake_case`, for example:

```text
connecting_two_barns.cpp
closing_the_farm.cpp
building_teams.cpp
flight_routes_check.cpp
```

## Purpose

The goal of this repository is not only to store accepted code, but to build a searchable archive of competitive programming patterns that can be reviewed before contests.

Over time, repeated ideas will be grouped into notes such as:

- Graph traversal and connected components
- Greedy patterns
- Binary search on monotonic predicates
- Prefix sums and difference arrays
- Dynamic programming
- DSU and offline processing
- Shortest paths
- Topological sort and DAG DP
- Bitmask DP
- Combinatorics and modular arithmetic
