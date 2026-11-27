#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using lli = long long int;
using ld = long double;
const ll MOD = 1e9 + 7;
const ll INF = 3e17;
using int128 = __int128;
using ull = unsigned long long;
using pll = pair<ll,ll>;
mt19937_64 randomized(chrono::steady_clock::now().time_since_epoch().count());
uniform_int_distribution<ll>dst(1, MOD - 1);
const ll MAX_N = 1e6 + 5;
const ll six = 1e6;
/*
 * Problem: I Would Walk 500 Miles
 * Contest: USACO 2019 US Open - Gold
 * Problem ID: 946
 * Link: https://usaco.org/index.php?page=viewproblem2&cpid=946
 *
 * Implementation: Version 2 - Mathematical Optimization
 * Optimization: Eliminate MST Construction using Cut Property
 *
 * Topics:
 *   - Graph Theory
 *   - Minimum Spanning Tree (MST)
 *   - Maximum Spacing K-Clustering
 *   - Maximin Optimization
 *   - Cut Property
 *   - Greedy Algorithms
 *   - Modular Arithmetic
 *   - Mathematical Observation
 *   - Monotonicity
 *   - Star Graph
 *   - Implicit Complete Graph
 *   - Closed-form Formula
 *   - Algorithm Elimination
 *
 * Objective:
 *   Partition N cows into exactly K non-empty groups
 *   such that the minimum distance between cows belonging
 *   to different groups is maximized.
 *
 *       M = min(w(u, v)), where group[u] != group[v]
 *
 *   This is equivalent to Maximum Spacing K-Clustering.
 *
 * Connection to MST:
 *   - Construct a Minimum Spanning Tree of the graph.
 *   - Remove the K - 1 largest edges from the MST.
 *   - The remaining N - K edges form K connected components.
 *   - The smallest removed edge determines the optimal M.
 *
 *   However, this problem has a special mathematical
 *   structure that allows us to determine the MST directly
 *   without running Prim or Kruskal.
 *
 * Mathematical Observation - Modular Simplification:
 *
 *   For i < j, the original edge weight is:
 *
 *       w(i, j) = (2019201913 * i + 2019201949 * j)
 *                 % 2019201997
 *
 *   Let P = 2019201997.
 *
 *   Observe that:
 *
 *       2019201913 = P - 84
 *       2019201949 = P - 48
 *
 *   Therefore:
 *
 *       w(i, j) = ((P - 84) * i + (P - 48) * j) % P
 *               = (P * (i + j) - 84 * i - 48 * j) % P
 *               = (-84 * i - 48 * j) mod P
 *
 *   Under the given constraints:
 *
 *       0 < 84 * i + 48 * j < P
 *
 *   Hence, the non-negative modular remainder is:
 *
 *       w(i, j) = P - 84 * i - 48 * j
 *
 *   For arbitrary distinct vertices u and v:
 *
 *       w(u, v) = P - 84 * min(u, v)
 *                   - 48 * max(u, v)
 *
 * Monotonicity:
 *   The edge weight decreases as either endpoint index
 *   increases, provided that the endpoint ordering is
 *   handled correctly.
 *
 *   Consequently, larger-indexed cows tend to have
 *   smaller pairwise distances and should be grouped
 *   together to maximize the inter-group spacing.
 *
 * MST Structure - Star Graph:
 *
 *   Consider an arbitrary vertex i, where 1 <= i < N.
 *
 *   Define the cut:
 *
 *       S = {i}
 *       T = V \ {i}
 *
 *   We prove that (i, N) is the unique minimum-weight
 *   edge crossing this cut.
 *
 *   Case 1: j > i
 *
 *       w(i, j) = P - 84 * i - 48 * j
 *
 *       w(i, j) - w(i, N)
 *           = 48 * (N - j)
 *
 *       This difference is positive for j < N.
 *       Therefore, the minimum is uniquely attained at j = N.
 *
 *   Case 2: j < i
 *
 *       w(j, i) = P - 84 * j - 48 * i
 *
 *       w(j, i) - w(i, N)
 *           = 84 * (i - j) + 48 * (N - i)
 *           > 0
 *
 *   Thus, (i, N) is the unique lightest edge crossing
 *   the singleton cut {i}.
 *
 *   By the Cut Property, edge (i, N) must belong to
 *   every Minimum Spanning Tree.
 *
 *   Applying this argument to every i < N gives:
 *
 *       MST = {(1, N), (2, N), ..., (N - 1, N)}
 *
 *   These N - 1 edges already form a spanning tree.
 *
 *   Therefore, the unique MST is a Star Graph
 *   centered at vertex N.
 *
 * Maximum Spacing K-Clustering:
 *
 *   The MST edge weights are:
 *
 *       w(i, N) = P - 84 * i - 48 * N
 *
 *   Since these weights strictly decrease as i increases:
 *
 *       w(1, N) > w(2, N) > ... > w(N - 1, N)
 *
 *   Removing the K - 1 largest MST edges is equivalent
 *   to removing:
 *
 *       (1, N), (2, N), ..., (K - 1, N)
 *
 *   This produces exactly K connected components:
 *
 *       {1}
 *       {2}
 *       ...
 *       {K - 1}
 *       {K, K + 1, ..., N}
 *
 *   The first K - 1 groups are singleton groups.
 *   The final group contains N - K + 1 cows.
 *
 *   The smallest removed edge is (K - 1, N).
 *
 *   Therefore, the maximum possible minimum distance
 *   between different groups is:
 *
 *       M = w(K - 1, N)
 *
 * Closed-form Formula:
 *
 *       M = P - 84 * (K - 1) - 48 * N
 *
 *   Equivalently:
 *
 *       M = 2019201997 - 84 * (K - 1) - 48 * N
 *
 * Alternative Correctness Proof - Pigeonhole Principle:
 *
 *   Consider the N - K + 2 cows with indices:
 *
 *       K - 1, K, ..., N
 *
 *   In any partition into K non-empty groups, these cows
 *   must occupy at least two different groups.
 *
 *   Otherwise, only K - 2 cows would remain to populate
 *   the other K - 1 non-empty groups, which is impossible.
 *
 *   Therefore, there exists a pair of cows i < j from
 *   this set belonging to different groups.
 *
 *   This observation alone does not identify their exact
 *   distance. A stronger argument considers the group
 *   containing cow N:
 *
 *   At least one cow i >= K - 1 must lie outside the
 *   group containing cow N. Otherwise, at most K - 2
 *   cows would remain outside that group.
 *
 *   Hence:
 *
 *       M <= w(i, N)
 *         <= w(K - 1, N)
 *
 *   The proposed singleton partition achieves exactly
 *   w(K - 1, N), establishing both the upper bound
 *   and its achievability.
 *
 * Approach:
 *   1. Read N and K.
 *   2. Evaluate the closed-form formula:
 *
 *        ans = 2019201997 - 84 * (K - 1) - 48 * N
 *
 *   3. Output the answer.
 *
 *   No explicit graph construction, edge enumeration,
 *   sorting, DSU, priority queue, or MST traversal
 *   is required.
 *
 * Implementation Details:
 *   - Cow indices are one-based.
 *   - The largest singleton index is K - 1, not K + 1.
 *   - Use long long for arithmetic consistency.
 *   - The formula also handles boundary cases K = 2
 *     and K = N.
 *
 * Time Complexity: O(1)
 * Space Complexity: O(1)
 *
 * Optimization Journey:
 *
 *   Version 1 - Dense Prim + K-Clustering:
 *     - Model the problem as an implicit complete graph.
 *     - Calculate edge weights on demand.
 *     - Construct an MST using Dense Prim.
 *     - Sort MST edge weights.
 *     - Return mst[N - K].
 *
 *     Time:  O(N^2)
 *     Space: O(N)
 *
 *   Version 2 - Mathematical Optimization:
 *     - Simplify the modular edge-weight expression.
 *     - Exploit monotonicity of the edge weights.
 *     - Apply the Cut Property to singleton cuts.
 *     - Prove that the MST is a Star Graph.
 *     - Derive the answer directly using a closed-form formula.
 *
 *     Time:  O(1)
 *     Space: O(1)
 *
 * General Patterns and Applications:
 *   - Maximum Spacing K-Clustering
 *   - MST Edge Removal
 *   - Singleton Cuts
 *   - Identifying Mandatory MST Edges
 *   - Exploiting Special Edge-weight Structures
 *   - Modular Arithmetic Simplification
 *   - Monotonicity-based Optimization
 *   - Pigeonhole Principle
 *   - Replacing Graph Algorithms with Mathematical Proofs
 *
 * Language: C++17
 */

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    freopen("walk.in", "r", stdin); freopen("walk.out", "w", stdout);
    ll n, k; cin >> n >> k;
    // From the formula from the statement -> we could simplify it
    // 2019201913x + 2019201949y = -84x - 48y (mod P), with P = 2019201997
    // As N ranges from 1 to N -> the second formula could not exceed P in absolute value
    // -> add P into the second formula, deriving a shorten form of distance calculation:
    // f(x, y) = P - 84x - 48y

    // As x and y increases -> the distance becomes smaller -> we want to maximize f(x, y) with a K-partition of the cows
    // Grouping all largest x, y into 1 group, K - 1 cows leftover to form K - 1 group
    // -> (n - (k - 1)) largest value into 1 group, K - 1 leftover into K - 1 different groups of size 1
    // -> the optimal M value is achieved by choosing the largest value lying beyond the group of largest cows for x
    // and choosing the largest value (n) for y as x < y (M is the min w(u, v), group[u] != group[v])

    cout << 2019201997 - 84 * (k - 1) - 48 * n;
}
