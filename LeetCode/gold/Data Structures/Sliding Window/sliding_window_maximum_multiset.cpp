/*
 * Problem: Sliding Window Maximum
 * Platform: LeetCode
 * Problem ID: 239
 * Difficulty: Hard
 * Link: https://leetcode.com/problems/sliding-window-maximum/
 *
 * Topics:
 *   - Sliding Window
 *   - Two Pointers
 *   - Sorted Sets
 *   - Multiset
 *   - Dynamic Maximum Query
 *
 * Approach: Sliding Window + Multiset
 *   - Initialize a multiset with the first k elements.
 *   - Maintain all elements within the current window
 *     in sorted order using a multiset.
 *   - Retrieve the maximum element using *s.rbegin().
 *   - Slide the window by removing the outgoing element
 *     and inserting the incoming element.
 *   - Use erase(find(x)) to remove exactly one occurrence
 *     of x instead of removing all duplicate elements.
 *   - Record the maximum of the final window separately.
 *
 * Time Complexity: O(N log K) for K >= 2
 *   - Insertion: O(log K)
 *   - Deletion (including lookup): O(log K)
 *   - Maximum query: O(1)
 *
 * Auxiliary Space Complexity: O(K)
 *   - Multiset stores exactly K elements per window.
 *   - Excludes the output array.
 *
 * Alternative Approaches:
 *   - Monotonic Deque: O(N) time, O(K) space.
 *   - Two Stacks (SWAG): O(N) time, O(K) space.
 */

using ll = long long;
class Solution {
public:
    vector<int> maxSlidingWindow(vector<int>& nums, ll k) {
        ll n = nums.size();

        multiset<ll> s; // use a multiset to query the maximum of the sliding window

        // k first element
        for(ll i = 0; i < k; i++) s.insert(nums[i]);

        vector<int> ans;
        for(ll i = k; i < n; i++){ // start at the position k + 1 ~ 1-index
            ll out = nums[i - k];
            ll in = nums[i];

            // insert max element of the window into ans
            ans.push_back(*s.rbegin());

            // move the window
            auto it = s.find(out);
            s.erase(it);
            s.insert(in);
        }
        ans.push_back(*s.rbegin()); // insert the max element of the last sliding window
        return ans;
    }
};
