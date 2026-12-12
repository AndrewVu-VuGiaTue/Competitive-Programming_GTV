/*
 * Problem: Sliding Window Maximum
 * Platform: LeetCode
 * Problem ID: 239
 * Difficulty: Hard
 * Link: https://leetcode.com/problems/sliding-window-maximum/
 *
 * Topics:
 *   - Sliding Window
 *   - Fixed-size Sliding Window
 *   - Two Stacks
 *   - Augmented Stack
 *   - Queue Simulation (FIFO)
 *   - Sliding Window Aggregation (SWAG)
 *   - Prefix Aggregation
 *   - State Restoration / Rollback
 *   - Lazy Transfer
 *   - Amortized Analysis
 *   - Associative Operations
 *
 * Approach: Sliding Window + Two Augmented Stacks
 *   - Simulate the FIFO behavior of a queue using
 *     two LIFO stacks:
 *
 *       in  : stores newly inserted elements.
 *       out : stores elements ready to be removed.
 *
 *   - Each stack stores a pair:
 *
 *         {value, maximum_so_far}
 *
 *     where maximum_so_far represents the maximum
 *     from the bottom of the stack to the current entry.
 *
 *   - Insert incoming elements into the in stack
 *     while maintaining its prefix maximum.
 *
 *   - Once the window contains K elements, prepare
 *     to remove its oldest element.
 *
 *   - If the out stack is empty, transfer all elements
 *     from in to out, reversing their order.
 *   - Recompute the aggregate maximum of out during
 *     the transfer rather than copying the old aggregate.
 *   - After transferring, the oldest element is located
 *     at the top of out, enabling FIFO deletion.
 *
 *   - Query the maximum of the current window:
 *
 *         max(in.top().second, out.top().second)
 *
 *     considering only non-empty stacks.
 *
 *   - Record the maximum and remove the oldest element
 *     using out.pop() to prepare for the next window.
 *
 * Key Observations:
 *   - A normal queue supports FIFO insertion and removal
 *     but cannot directly query the maximum in O(1).
 *
 *   - An augmented stack supports constant-time maximum
 *     queries by storing the aggregate of every prefix.
 *
 *   - Popping an augmented stack naturally restores
 *     its previous aggregate without recomputation.
 *     This resembles a rollback operation.
 *
 *   - Two stacks combine the FIFO behavior of a queue
 *     with the aggregation capability of a stack.
 *
 *   - The logical queue is divided into two parts:
 *
 *         Older elements: out (top to bottom)
 *         Newer elements: in  (bottom to top)
 *
 *   - The maximum of the entire window is obtained
 *     by combining the maximum of both parts.
 *
 *   - Transfer elements only when out becomes empty
 *     and a removal is required (lazy transfer).
 *
 *   - Unlike a monotonic deque, this approach retains
 *     all elements instead of discarding dominated ones.
 *
 * Invariants:
 *   - Every stack entry stores the correct maximum
 *     from the bottom to that entry.
 *   - Every element in out is older than every
 *     element in in.
 *   - The oldest element is at out.top() after
 *     transferring when necessary.
 *   - Both stacks collectively represent the current
 *     logical sliding window.
 *
 * Amortized Analysis:
 *   Each element undergoes at most four stack operations:
 *
 *       1. Push into in.
 *       2. Pop from in during transfer.
 *       3. Push into out during transfer.
 *       4. Pop from out when leaving the window.
 *
 *   - Each element is transferred at most once.
 *   - No element moves backward from out to in.
 *   - A single transfer may cost O(K), but the total
 *     number of stack operations is bounded by O(N).
 *
 *   Therefore:
 *
 *         Total operations <= 4 * N
 *
 * Time Complexity: O(N)
 *   - Insertion: O(1).
 *   - Transfer: O(K) worst case, O(1) amortized
 *     per queue operation.
 *   - Removal: O(1) after any necessary transfer.
 *   - Maximum query: O(1).
 *
 * Auxiliary Space Complexity: O(K)
 *   - Both stacks collectively store at most K elements.
 *   - Each element stores one value and one aggregate.
 *   - Excludes the output array.
 *
 * Generalization: Sliding Window Aggregation (SWAG)
 *   - The two-stack technique supports associative
 *     aggregation operations:
 *
 *         (a op b) op c = a op (b op c)
 *
 *   - Examples:
 *       Maximum / Minimum
 *       Sum
 *       GCD / LCM
 *       Bitwise AND / OR
 *       Matrix Multiplication
 *
 *   - Unlike monotonic deque, SWAG does not require
 *     a dominance property between elements.
 *   - For non-commutative operations, the aggregation
 *     order of each stack must be maintained correctly.
 *   - O(1) amortized updates and queries assume that
 *     each aggregate combination costs O(1).
 *
 * Alternative Approaches:
 *   - Sliding Window + Multiset:
 *       O(N log(K + 1)) time, O(K) auxiliary space.
 *
 *   - Monotonic Deque (Storing Indices):
 *       O(N) time, O(K) auxiliary space.
 *
 *   - Monotonic Deque (Storing Values):
 *       O(N) time, O(K) auxiliary space.
 */

using ll = long long;
using pll = pair<ll, ll>;

class Solution {
public:
    vector<int> maxSlidingWindow(vector<int>& nums, ll k) {
        ll n = nums.size();
        vector<int> ans;

        // Approach: Using two stacks to simulate the FIFO of queue
        // The first stack for incoming elements
        // The second for outgoing elements
        // pll: first means the current elements, second means the largest value so far
        stack<pll> in, out;
        for(ll i = 0; i < n; i++){
            in.push({nums[i], max((ll)nums[i], in.empty() ? nums[i] : in.top().second)});
            
            // Lazy Propagation update - transfer(update ans) only wheen needed 
            if(i >= k - 1){
                if(out.empty()){ // Transfer when needed
                    while(!in.empty()){
                        ll mx = out.empty() ? in.top().first : out.top().second;
                        out.push({in.top().first, max(mx, in.top().first)});
                        in.pop();
                    }                  
                }
                ll mx;
                if(in.empty() || out.empty()) mx = in.empty() ? out.top().second : in.top().second;
                else mx = max(in.top().second, out.top().second);
                ans.push_back(mx); 
                out.pop();
            }
        }
        return ans;
    }
};