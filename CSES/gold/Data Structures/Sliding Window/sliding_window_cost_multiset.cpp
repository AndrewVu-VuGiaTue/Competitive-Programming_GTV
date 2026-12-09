#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using lli = long long int;
using ld = long double;
const ll MOD = 998244353;
const ll INF = 3e17;
using int128 = __int128;
using ull = unsigned long long;
using pll = pair<ll,ll>;
using pld = pair<ld, ll>;
mt19937_64 randomized(chrono::steady_clock::now().time_since_epoch().count());
uniform_int_distribution<ll>dst(1, MOD - 1);
const ll MAX_N = 1e6 + 5;
const ll six = 1e6;
/*
 * Problem: Sliding Window Cost
 * Platform: CSES Problem Set
 * Category: Sorting and Searching
 * Problem ID: 1077
 * Link: https://cses.fi/problemset/task/1077/
 *
 * Topics:
 *   - Sliding Window
 *   - Two Pointers
 *   - Sorted Sets
 *   - Two Multisets
 *   - Dynamic Median Query
 *   - Running Sum
 *   - Order Statistics
 *   - Minimum Absolute Deviation
 *   - Lambda Functions
 *   - Data Structure Invariants
 *
 * Approach: Sliding Window + Two Multisets + Running Sum
 *   - The median minimizes the sum of absolute differences
 *     between all elements and a common target value.
 *   - Maintain two multisets, low and high, representing
 *     the lower and upper halves of the current window.
 *
 *   - Maintain three essential invariants:
 *
 *       1. Ordering Invariant:
 *          max(low) <= min(high), when both are non-empty.
 *
 *       2. Size Invariant:
 *          low.size() == high.size()
 *          or low.size() == high.size() + 1.
 *
 *       3. Running Sum Invariant:
 *          sumLow  = sum of all elements in low.
 *          sumHigh = sum of all elements in high.
 *
 *   - Retrieve the lower median using *low.rbegin()
 *     in O(1) time.
 *   - Update running sums during every insertion,
 *     deletion, and rebalancing operation.
 *   - Slide the window by removing the outgoing element
 *     and inserting the incoming element.
 *
 * Mathematical Derivation:
 *   Let m = median of the current window.
 *
 *       cost = sum(|x - m|) for all x in the window
 *
 *   Since all elements in low are <= m:
 *
 *       costLow = m * low.size() - sumLow
 *
 *   Since all elements in high are >= m:
 *
 *       costHigh = sumHigh - m * high.size()
 *
 *   Combining both contributions:
 *
 *       cost = costLow + costHigh
 *            = sumHigh - sumLow
 *              + m * (low.size() - high.size())
 *
 *   Due to the size invariant of a full window:
 *
 *       If K is even: low.size() - high.size() = 0
 *       If K is odd:  low.size() - high.size() = 1
 *
 *   Therefore:
 *
 *       cost = sumHigh - sumLow + (K % 2) * m
 *
 *   This formula allows minimum cost queries in O(1).
 *
 * Key Observations:
 *   - Maintaining the cost directly by subtracting the
 *     outgoing contribution and adding the incoming one
 *     is insufficient when the median changes.
 *   - Instead, maintain independent running sums and
 *     reconstruct the answer from the current median.
 *   - Splitting the window into two balanced multisets
 *     transforms a median query into an endpoint query.
 *   - Each insertion or deletion requires at most one
 *     element transfer to restore the size invariant.
 *   - Multisets correctly handle duplicate elements.
 *   - Use long long to prevent integer overflow.
 *
 * Time Complexity: O(N log(K + 1))
 *   - Insertion: O(log(K + 1)).
 *   - Deletion: O(log(K + 1)).
 *   - Rebalancing: O(log(K + 1)).
 *   - Running sum update: O(1).
 *   - Median query: O(1).
 *   - Minimum cost query: O(1).
 *
 * Auxiliary Space Complexity: O(K)
 *   - Two multisets collectively store K elements.
 *   - Running sums require O(1) additional space.
 *   - Excludes the input and output arrays.
 *
 * Alternative Approaches:
 *   - Fenwick Trees + Coordinate Compression.
 *   - Segment Tree with Frequency and Sum Information.
 *
 * Related Problem:
 *   - CSES 1076 - Sliding Window Median.
 *   - Extend the two-multiset median data structure
 *     by maintaining the running sum of each half.
 */

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll n, k; cin >> n >> k;
    vector<ll> a(n);
    for(auto &x : a) cin >> x;


    // Important Observation: the cost to make all the elements in the array to be equal -> take median as the goal, turn every elements to median
    // Use sliding window + multiset to query the median
    // Important observation: we need to find the k/2-th element of the set
    // -> using *(next, k/2) costs k / 2 steps, not O(1) -> can be TLE
    // -> using two multisets low + high 
    // when querying the median: low.rbegin() ~ O(1)
    multiset<ll> low, high;

    // Build a data structure to insert + delete the elements from two multisets
    // Most importantly, the implementation of "balance" is to help keep the size of low is equal
    // or greater than at most 1 than the size of high for valid querying

    // Maintain sumLow and sumHigh to query the minimum absolute deviation from the median in O(1).
    // cost = abs(sum of all elements in low - low_size * med) + abs(sum of all elements in high - high_size * med)
    // -> cost = sumHigh - sumLow + med(low - high) (as sumLow <= med * low and low_size is always greater or equal to high_size)
    // if k % 2 == 0 -> low = high | if k % 2 != 0 -> low = high + 1 (different at most 1)
    ll sumLow = 0, sumHigh = 0;
    auto balance = [&](){
        while(low.size() > high.size() + 1){ // different more than 1
            ll out = *low.rbegin();
            low.erase(prev(low.end()));
            high.insert(out);
            sumLow -= out;
            sumHigh += out;
        }

        while(low.size() < high.size()){
            ll out = *high.begin();
            high.erase(high.begin());
            low.insert(out);
            sumHigh -= out;
            sumLow += out;
        }
    };
    auto insert = [&](ll x){
        if(low.empty() || x <= *low.rbegin()){
            low.insert(x);
            sumLow += x;
        }
        else{
            high.insert(x);
            sumHigh += x;
        }
        balance();
    };
    auto erase = [&](ll x){
        auto it = low.find(x);
        if(it != low.end()){
            low.erase(it);
            sumLow -= x;
        }
        else{
            high.erase(high.find(x));
            sumHigh -= x;
        }
        balance();
    };
    // Build a function to get cost
    auto get_cost = [&](){
        return sumHigh - sumLow + (k % 2) * (*low.rbegin());
    };

    vector<ll> ans; 
    // first k elements
    for(ll i = 0; i < k; i++) insert(a[i]);
    ans.push_back(get_cost());

    // Sliding window
    for(ll i = k; i < n; i++){
        ll in = a[i];
        ll out = a[i - k];
        
        erase(out);
        insert(in);

        ans.push_back(get_cost());
    }

    for(auto &x : ans) cout << x << " ";
}