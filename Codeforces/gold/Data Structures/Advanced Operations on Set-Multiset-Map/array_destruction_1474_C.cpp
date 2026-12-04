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
 * Problem: Array Destruction
 * Problem ID: Codeforces 1474C
 * Platform: Codeforces
 * Link: https://codeforces.com/problemset/problem/1474/C
 *
 * Topics:
 *   - Greedy Algorithm
 *   - Forced Greedy
 *   - Brute Force Initial State Enumeration
 *   - Sorted Sets
 *   - Multiset
 *   - Deterministic Simulation
 *   - Search Space Reduction
 *   - Proof by Contradiction
 *
 * Approach:
 *   Sort the array and enumerate all possible initial sums
 *   involving the maximum element.
 *
 *   For each initial sum, maintain a multiset of remaining
 *   elements and greedily remove the current maximum together
 *   with its required complement.
 *
 * Key Observation 1: Forced Maximum Selection
 *   Let M be the largest remaining element and x be the
 *   current target sum.
 *
 *   Suppose we remove two other elements a and b satisfying:
 *       a + b = x
 *       a <= b <= M
 *
 *   The next target sum becomes:
 *       x_new = max(a, b) = b <= M
 *
 *   Since all array elements are strictly positive,
 *   for any remaining element c:
 *
 *       M + c > M >= x_new
 *
 *   Furthermore, the target sum strictly decreases after
 *   every successful operation.
 *
 *   Therefore, M can never be removed in any future operation,
 *   making it impossible to destroy the entire array.
 *
 *   Thus, selecting the current maximum is mandatory.
 *
 * Key Observation 2: Search Space Reduction
 *   Without the greedy observation, there are O(N^2)
 *   possible initial pairs.
 *
 *   Since the initial pair must contain the maximum element,
 *   only 2*N - 1 initial pairs need to be considered:
 *
 *       initial_sum = a[i] + a[2*N - 1]
 *
 *   This reduces the initial search space from O(N^2)
 *   to O(N).
 *
 * Key Observation 3: Deterministic Greedy Simulation
 *   Once the initial sum is fixed, every subsequent pair
 *   is uniquely determined by:
 *
 *       mx = maximum remaining element
 *       complement = x - mx
 *
 *   If the required complement does not exist, the current
 *   initial sum cannot produce a valid destruction sequence.
 *
 *   Otherwise, remove both elements and update:
 *
 *       x = mx
 *
 *   No additional branching or backtracking is required.
 *
 * Algorithm:
 *   1. Sort all 2*N elements in ascending order.
 *
 *   2. Enumerate each possible initial pair containing
 *      the maximum element.
 *
 *   3. For each candidate:
 *      - Initialize a fresh multiset containing all elements.
 *      - Store the initial target sum separately.
 *
 *      While the multiset is not empty:
 *        - Extract the current maximum mx.
 *        - Remove exactly one occurrence of mx.
 *        - Find complement = x - mx.
 *        - If complement does not exist, reject this candidate.
 *        - Otherwise, remove exactly one occurrence of it.
 *        - Record the pair (mx, complement).
 *        - Update the target sum to mx.
 *
 *   4. If the multiset becomes empty successfully:
 *      - Output YES.
 *      - Output the initial target sum.
 *      - Output the recorded destruction sequence.
 *
 *   5. If all candidates fail, output NO.
 *
 * Important Implementation Details:
 *   - Use multiset instead of set to preserve duplicate values.
 *   - Always remove the maximum before finding its complement
 *     to prevent using the same occurrence twice.
 *   - Use erase(iterator) to remove exactly one occurrence.
 *   - Never dereference an iterator after erasing it.
 *   - Reset the multiset and answer vector for each candidate.
 *   - Preserve initial_sum separately because x changes
 *     throughout the simulation.
 *   - Terminate immediately after finding a valid sequence.
 *
 * Invariants:
 *   - Each successful operation removes exactly two elements.
 *   - At the beginning of each iteration:
 *       s.size() + 2 * ans.size() = 2 * N
 *   - Each removed pair sums to the current target sum.
 *   - The target sum strictly decreases after each operation.
 *   - The current maximum must be removed at every iteration.
 *
 * General Pattern:
 *   Initial State Enumeration + Forced Greedy Simulation.
 *
 *   Prove that a particular choice is mandatory, use this
 *   property to reduce the initial search space, and then
 *   simulate deterministic transitions efficiently.
 *
 * Complexity Analysis:
 *   - Sorting: O(N log N)
 *   - Number of initial candidates: O(N)
 *   - Multiset construction from sorted array: O(N)
 *   - Simulation per candidate: O(N log N)
 *
 * Time Complexity: O(N^2 log N) per test case
 * Space Complexity: O(N)
 */

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll t; cin >> t;
    while(t--){
        ll n; cin >> n;
        vector<ll> a(2 * n);
        for(auto &x : a) cin >> x;

        // Important observation: Normally, we would have at max n ^ 2 different sums from the values of a pair (i, j)
        // However, if we take the condition that the next x must be the max of (a[i], a[j])
        //, we must prioritize to delete the current largest value of the array at anytime
        // If we don't, there will not be any value (sum) capable of destroy the largest value (all elements >= 1)
        // -> we only need to consider 2 * N - 1 different sums at max (O(N)) to solve this problem
        sort(a.begin(), a.end()); // easier to retrieve max 

        bool has_printed = false;
        for(ll i = 0; i < 2 * n - 1; i++){ // the outer loop to simulate different sums
            ll x = a[i] + a[2 * n - 1];
            ll initial_sum = x;

            multiset<ll> s(a.begin(), a.end()); // use a multiset for simulation and fast queries
            // a is already sorted -> this operation is O(N)
            vector<pll> ans;
            bool valid = true;

            // Start simulation
            while(!s.empty()){
                // Extract the maximum element
                auto it = prev(s.end());
                ll mx = *it;
                s.erase(it);

                // Find the another number adding up with max to create the current sum (x)
                ll complement = x - mx;
                auto it_c = s.find(complement);

                if(it_c == s.end()){
                    valid = false; // does not find a valid complement -> the current case initial sum not satisfying
                    break;
                }
                s.erase(it_c);
                ans.push_back({mx, complement});
                
                x = mx; // update next x
            }

            if(valid){
                cout << "YES\n";
                cout << initial_sum << "\n";
                for(auto [first, second] : ans) cout << first << " " << second << "\n";
                has_printed = true;
                break;
            }
        }
        if(!has_printed) cout << "NO\n";
    }
}