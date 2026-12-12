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
 *   - Amortized Analysis
 *
 * Approach: Monotonic Decreasing Deque (Storing Indices)
 *   - Maintain a deque storing indices of potential
 *     maximum elements within the current sliding window.
 *
 *   - For each right endpoint i, the current window is:
 *
 *         [i - k + 1, i]
 *
 *   - Remove expired indices from the front:
 *
 *         while(!dq.empty() && dq.front() <= i - k)
 *             dq.pop_front();
 *
 *   - Remove dominated elements from the back:
 *
 *         while(!dq.empty() && nums[dq.back()] < nums[i])
 *             dq.pop_back();
 *
 *   - Insert the current index:
 *
 *         dq.push_back(i);
 *
 *   - Once the window contains k elements, retrieve
 *     its maximum using the index at the front:
 *
 *         if(i >= k - 1)
 *             ans.push_back(nums[dq.front()]);
 *
 * Key Observations:
 *   - Store indices instead of values to identify
 *     expired elements efficiently.
 *   - If j < i and nums[j] < nums[i], index j is
 *     dominated by index i because:
 *
 *       1. nums[i] is strictly greater than nums[j].
 *       2. Index i expires later than index j.
 *
 *   - Therefore, index j can be permanently removed
 *     without affecting any future maximum query.
 *   - Unlike a multiset, the deque does not need to
 *     maintain every element within the current window.
 *   - Using a strict comparison (<) preserves equal
 *     elements in the deque, which is also valid.
 *
 * Invariants:
 *   - Indices are strictly increasing from front to back.
 *   - Corresponding values are monotonically non-increasing:
 *
 *         nums[dq[0]] >= nums[dq[1]] >= ... >= nums[dq.back()]
 *
 *   - All stored indices belong to the current window.
 *   - The front of the deque always represents
 *     the maximum element of the current window.
 *
 * Amortized Analysis:
 *   - Each index is pushed into the deque exactly once.
 *   - Each index is removed at most once, either through
 *     pop_front() when expired or pop_back() when dominated.
 *   - Therefore, despite the nested while loops, the
 *     total number of deque operations is O(N).
 *
 * Time Complexity: O(N)
 *   - Push operation: O(1).
 *   - Expired element removal: O(1) amortized.
 *   - Dominated element removal: O(1) amortized.
 *   - Maximum query: O(1).
 *
 * Auxiliary Space Complexity: O(K)
 *   - The deque stores at most K indices.
 *   - Excludes the output array.
 *
 * Alternative Approaches:
 *   - Sliding Window + Multiset:
 *       O(N log(K + 1)) time, O(K) auxiliary space.
 *   - Sliding Window Aggregation using Two Stacks (SWAG):
 *       O(N) time, O(K) auxiliary space.
 *
 * Related Problems:
 *   - CSES 1644 - Maximum Subarray Sum II.
 *   - USACO 2017 December Gold - Haybale Feast.
 */

using ll = long long;
class Solution {
public:
    vector<int> maxSlidingWindow(vector<int>& nums, ll k) {
        ll n = nums.size();
        vector<int> ans;
        deque<ll> dq;
        
        // Approach: Using dequeue storing indices
        for(ll i = 0; i < n; i++){
            // Remove outdated entry ~ not belong to the current window
            while(!dq.empty() && dq.front() <= i - k) dq.pop_front();
            
            // Remove all the previous elements < current,
            // as they no longer contribute to the max value of the latter windows
            while(!dq.empty() && nums[dq.back()] < nums[i]) dq.pop_back();

            dq.push_back(i); // add current element
            if(i >= k - 1) ans.push_back(nums[dq.front()]);
        }
        return ans;
    }
};