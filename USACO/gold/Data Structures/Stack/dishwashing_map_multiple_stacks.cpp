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
 * Problem: Dishwashing
 * Contest: USACO 2019 February - Gold
 * Problem: 2
 * Link: https://usaco.org/index.php?page=viewproblem2&cpid=922
 *
 * Version 1: Ordered Map + Multiple Monotonic Stacks
 *
 * Topics:
 *   - Greedy Algorithm
 *   - Monotonic Stack (Decreasing)
 *   - Ordered Map
 *   - Binary Search (upper_bound)
 *   - Online Processing
 *   - Greedy Stays Ahead
 *   - Forced Operations
 *   - Amortized Analysis
 *
 * Data Structure:
 *   - map<ll, stack<ll>>
 *   - Key: bottom value of each soapy stack.
 *   - Value: corresponding monotonic decreasing stack.
 *   - max_washed: maximum value among all washed dishes.
 *
 * Key Observations:
 *   - Each soapy stack must be strictly decreasing
 *     from bottom to top.
 *   - The bottom values of all stacks must be strictly
 *     increasing from left to right.
 *   - Reading all stacks from left to right and top
 *     to bottom must produce a strictly increasing sequence.
 *   - Each incoming dish must be placed into the leftmost
 *     stack whose bottom is strictly greater than itself.
 *   - Washing is irreversible. Therefore, delaying washing
 *     until necessary preserves maximum flexibility
 *     for future dishes.
 *
 * Approach:
 *   - Process dishes sequentially from left to right.
 *   - If cur < max_washed, the current prefix is invalid.
 *     Return the number of previously processed dishes.
 *   - Use mp.upper_bound(cur) to find the target stack.
 *
 *   Case 1: No suitable stack exists.
 *     - Create a new stack at the rightmost position.
 *
 *   Case 2: Target stack's top is greater than cur.
 *     - Directly push cur without washing any dishes.
 *
 *   Case 3: Target stack's top is smaller than cur.
 *     - Wash all stacks preceding the target stack.
 *     - Update max_washed using their bottom values.
 *     - Remove these stacks from the ordered map.
 *     - Pop all blocking dishes smaller than cur
 *       from the target stack.
 *     - Update max_washed after each pop.
 *     - Push cur into the target stack.
 *
 * Greedy Correctness:
 *   - Choosing any stack to the left of the target
 *     violates the ordering within that stack.
 *   - Choosing any stack to the right of the target
 *     violates the ordering between stacks.
 *   - Washing blocking dishes is a forced operation.
 *   - Unnecessary washing only increases max_washed,
 *     restricting the set of feasible future dishes.
 *   - Therefore, choosing the correct stack and minimizing
 *     forced washing preserves the feasibility of every
 *     achievable prefix.
 *
 * Implementation Notes:
 *   - The bottom is the maximum value within each stack.
 *     Entire preceding stacks can therefore be removed
 *     without individually popping every dish.
 *   - Erasing other elements from std::map does not
 *     invalidate the iterator pointing to the target stack.
 *   - Each dish is inserted once and removed at most once.
 *   - Each stack is created and erased at most once.
 *
 * Time Complexity: O(N log N)
 * Space Complexity: O(N)
 *
 * Reference:
 *   - USACO Guide Gold: Stacks
 *   - https://usaco.guide/gold/stacks?lang=cpp
 */


 
int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    freopen("dishes.in", "r", stdin);
    freopen("dishes.out", "w", stdout);
    ll n; cin >> n;
    vector<ll> a(n);
    for(auto &x : a) cin >> x;

    // Approach: Map + Many Monotonic Stacks
    // To ensure the condition: Largest at the top, smallest at the bottom,
    // when reading from left to right, top to bottom, the sequence must form an increasing one:
    // 1 < 2 < 3 < 5 < ... (the problem ensures all dishes are different)
    
    // *Observation for Greedy:
    // 1: we must place the current at the stack which has the bottom of lowest value and > current dish
    // (the bottom must form an increasing sequence)
    // 2: only popping the top (washing) when it comes to a value < current dish, 
    // leaving smaller stacks to have enough space to handle when it comes to a smaller value than current in the future

    map<ll, stack<ll>> mp; // first: the label of a stack (bottom value) | second: stack
    ll max_washed = -1; // unreachable yet
    // Processing dishes
    for(ll i = 0; i < n; i++){
        // Case 1: invalid prefix
        if(a[i] < max_washed){ 
            cout << i; // i is the number of already processed dishes 
            return 0;
        }

        // Find the smallest bottom to place the current dish
        auto it = mp.upper_bound(a[i]);

        // Case 2: create a new stack
        if(it == mp.end()){
            mp[a[i]].push(a[i]);
            continue;
        }

        // Case 3: direct insertion
        if(it->second.top() > a[i]){
            it->second.push(a[i]);
            continue;
        }

        // Case 4: forced washing
        
        // wash all stacks preceding the target stack
        // the bottom of previous stacks is the largest value of that stack
        // so using ->first(bottom of a stack) is enough
        while(mp.begin() != it){
            auto remove = mp.begin();
            max_washed = max(max_washed, remove->first);
            mp.erase(remove);
        }

        // wash all the blocking dishes of the target stack
        while(it->second.top() < a[i]){
            max_washed = max(max_washed, it->second.top());
            it->second.pop();
        }
        // add the current dish
        it->second.push(a[i]);
    }

    // all the dishes have been washed
    cout << n;
}

