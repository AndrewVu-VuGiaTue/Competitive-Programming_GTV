/*
 * Problem: 502. IPO
 * Platform: LeetCode
 * Difficulty: Hard
 * Link: https://leetcode.com/problems/ipo/
 *
 * Topics:
 *   - Greedy
 *   - Priority Queue (Min Heap + Max Heap)
 *   - Dynamic Candidate Selection
 *   - Greedy Exchange Argument
 *
 * Key Observations:
 *   - Required capital is an eligibility constraint,
 *     not a cost deducted from the current capital.
 *
 *   - Completing a project increases the current capital
 *     by its profit, potentially unlocking more projects.
 *
 *   - Among all currently affordable projects, choosing
 *     the one with maximum profit maximizes our capital
 *     and preserves or expands future opportunities.
 *
 * Approach:
 *   1. Maintain a min-heap of {required capital, profit}
 *      containing all projects not yet unlocked.
 *
 *   2. Maintain a max-heap containing the profits of
 *      all affordable but unselected projects.
 *
 *   3. For each of at most K iterations:
 *        - Transfer all affordable projects from the
 *          min-heap into the max-heap.
 *        - If the max-heap is empty, terminate early.
 *        - Extract the maximum profit.
 *        - Add it to the current capital.
 *
 *   4. Return the final capital.
 *
 * Greedy Correctness:
 *   - Selecting a project with maximum available profit
 *     produces at least as much capital as selecting
 *     any other affordable project.
 *
 *   - By the exchange argument, an optimal sequence can
 *     be rearranged to select this greedy choice first
 *     without decreasing the final capital.
 *
 * Complexity:
 *   - Time:  O(N log N)
 *   - Space: O(N)
 *
 * General Pattern:
 *   - One attribute determines candidate eligibility.
 *   - Another attribute determines candidate priority.
 *   - Maintain separate data structures to efficiently
 *     unlock candidates and extract the optimal choice.
 */

using ll = long long;
using pll = pair<ll, ll>;
class Solution {
public:
    int findMaximizedCapital(int k, int w, vector<int>& profits, vector<int>& capital) {
        ll n = profits.size();
        // Approach: 2 Priority Queues + Greedy
        
        // Min-heap: {required capital, profit}
        priority_queue<pll, vector<pll>, greater<pll>> pq;

        // Max-heap: available profit for greedy
        priority_queue<ll> available;

        // Insert into pq for processing
        for(ll i = 0; i < n; i++) pq.push({capital[i], profits[i]});

        // Processing
        ll ans = w;
        for(ll i = 0; i < k; i++){
            while(!pq.empty() && pq.top().first <= ans){
                available.push(pq.top().second); // insert into available profit
                pq.pop();
            }

            // No available project to increase capital
            if(available.empty()) break;

            // Greedily take the maximum profit
            ans += available.top();
            available.pop();
        }
        ans = (int)ans;
        return ans;
    }
};