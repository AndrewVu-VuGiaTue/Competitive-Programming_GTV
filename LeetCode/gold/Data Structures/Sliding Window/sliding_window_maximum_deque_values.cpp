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
 *   - Two Pointers
 *   - Monotonic Deque
 *   - Dynamic Maximum Query
 *   - Dominance Property
 *   - Duplicate Handling
 *   - Amortized Analysis
 *
 * Approach: Monotonic Decreasing Deque (Storing Values)
 *   - Maintain a deque storing values of potential
 *     maximum candidates instead of their indices.
 *
 *   - For each incoming element nums[i], remove all
 *     strictly smaller elements from the back:
 *
 *         while(!dq.empty() && dq.back() < nums[i])
 *             dq.pop_back();
 *
 *   - Insert the current value:
 *
 *         dq.push_back(nums[i]);
 *
 *   - Once the window contains k elements, retrieve
 *     its maximum directly from the front:
 *
 *         if(i >= k - 1)
 *             ans.push_back(dq.front());
 *
 *   - After querying the maximum, shrink the window
 *     by removing the outgoing element if it matches
 *     the front of the deque:
 *
 *         if(i >= k - 1 && !dq.empty() &&
 *            dq.front() == nums[i - k + 1])
 *             dq.pop_front();
 *
 * Key Observations:
 *   - A smaller element appearing before a larger
 *     element can never become a future maximum
 *     while the larger element remains in the window.
 *   - Such dominated elements can be permanently removed.
 *   - Unlike the index-based approach, this implementation
 *     identifies expired elements using their values.
 *   - Duplicate values must therefore be preserved
 *     to correctly track individual occurrences.
 *
 * Important: Strict Comparison (<) vs. Non-strict (<=)
 *   - Use dq.back() < nums[i] when removing dominated
 *     candidates.
 *   - Using <= would remove previous equal values,
 *     losing information about individual occurrences.
 *   - When an outgoing element equals the current maximum,
 *     the algorithm could incorrectly remove a newer
 *     occurrence that still belongs to the window.
 *
 *   Counterexample:
 *       nums = {5, 5, 3}, k = 2
 *
 *       Expected output: {5, 5}
 *       Output using <=: {5, 3}
 *
 * Invariants:
 *   - Values are monotonically non-increasing:
 *
 *         dq[0] >= dq[1] >= ... >= dq.back()
 *
 *   - Equal-valued candidates are retained.
 *   - Candidate occurrences preserve their relative
 *     insertion order.
 *   - Before querying, all stored candidates belong
 *     to the current window.
 *   - The front contains the current window maximum.
 *
 * Amortized Analysis:
 *   - Each element occurrence is pushed exactly once.
 *   - Each occurrence is removed at most once, either
 *     from the back when dominated or from the front
 *     when expired.
 *   - Therefore, the total number of deque operations
 *     is O(N), despite the nested while loop.
 *
 * Time Complexity: O(N)
 *   - Insertion: O(1).
 *   - Dominated candidate removal: O(1) amortized.
 *   - Expired candidate removal: O(1).
 *   - Maximum query: O(1).
 *
 * Auxiliary Space Complexity: O(K)
 *   - The deque stores at most K candidate occurrences.
 *   - Excludes the output array.
 *
 * Alternative Approaches:
 *   - Sliding Window + Multiset:
 *       O(N log(K + 1)) time, O(K) auxiliary space.
 *   - Monotonic Deque (Storing Indices):
 *       O(N) time, O(K) auxiliary space.
 *   - Sliding Window Aggregation using Two Stacks (SWAG):
 *       O(N) time, O(K) auxiliary space.
 */

using ll = long long;
class Solution {
public:
    vector<int> maxSlidingWindow(vector<int>& nums, ll k) {
        ll n = nums.size();
        vector<int> ans;
        deque<ll> dq;
        
        // Approach: Sliding Window + Deque storing values
        for(ll i = 0; i < n; i++){
            // Remove all the previous elements < current, as
            // they no longer contribute to latter window
            while(!dq.empty() && dq.back() < nums[i]) dq.pop_back();

            dq.push_back(nums[i]);
            if(i >= k - 1) ans.push_back(dq.front());
            
            // Shrinking window, checking whether the front element is equal to the 
            // left end point of the window
            // If yes, this element no longer contributes to latter windows
            // -> remove
            if(i >= k - 1 && !dq.empty() && dq.front() == nums[i - k + 1]) dq.pop_front();
        }
        return ans;
    }
};