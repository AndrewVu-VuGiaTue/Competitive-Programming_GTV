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
 * Problem: Sliding Window Median
 * Platform: CSES Problem Set
 * Category: Sorting and Searching
 * Problem ID: 1076
 * Link: https://cses.fi/problemset/task/1076/
 *
 * Topics:
 *   - Sliding Window
 *   - Two Pointers
 *   - Sorted Sets
 *   - Two Multisets
 *   - Dynamic Median Query
 *   - Order Statistics
 *   - Lambda Functions
 *   - Data Structure Invariants
 *
 * Approach: Sliding Window + Two Multisets
 *   - Maintain two multisets, low and high, to represent
 *     the lower and upper halves of the current window.
 *   - Maintain two essential invariants:
 *
 *       1. Ordering Invariant:
 *          max(low) <= min(high), when both are non-empty.
 *
 *       2. Size Invariant:
 *          low.size() == high.size()
 *          or low.size() == high.size() + 1.
 *
 *   - Insert a new element into the appropriate multiset
 *     by comparing it with the maximum element of low.
 *   - Remove the outgoing element from either multiset,
 *     deleting exactly one occurrence using an iterator.
 *   - Rebalance the two multisets after each insertion
 *     or deletion by transferring boundary elements.
 *   - Retrieve the lower median using *low.rbegin()
 *     in O(1) time.
 *   - Slide the window by removing the outgoing element
 *     and inserting the incoming element.
 *
 * Key Observations:
 *   - std::next() on a multiset takes linear time because
 *     multiset provides bidirectional iterators rather
 *     than random-access iterators.
 *   - Querying the median directly using
 *     *next(s.begin(), (k - 1) / 2) costs O(K).
 *   - Splitting the window into two balanced multisets
 *     transforms an order statistic query into an
 *     endpoint query.
 *   - The median is always the maximum element of low.
 *   - Multisets correctly handle duplicate elements.
 *   - Each insertion or deletion requires at most one
 *     element transfer to restore the size invariant.
 *
 * Time Complexity: O(N log(K + 1))
 *   - Insertion: O(log(K + 1)).
 *   - Deletion: O(log(K + 1)).
 *   - Rebalancing: O(log(K + 1)).
 *   - Median query: O(1).
 *
 * Auxiliary Space Complexity: O(K)
 *   - Both multisets collectively store K elements.
 *   - Excludes the input and output arrays.
 *
 * Alternative Approaches:
 *   - Single Multiset + Maintained Median Iterator.
 *   - Order Statistic Tree (GNU PBDS).
 *   - Fenwick Tree + Coordinate Compression.
 *   - Segment Tree + Coordinate Compression.
 *
 * Related Problem:
 *   - CSES 1077 - Sliding Window Cost.
 *   - Extend this approach by maintaining the sum of
 *     elements in each multiset.
 */

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll n, k; cin >> n >> k;
    vector<ll> a(n);
    for(auto &x : a) cin >> x;

    // Use sliding window + multiset to query the median
    // Important observation: we need to find the k/2-th element of the set
    // -> using *(next, k/2) costs k / 2 steps, not O(1) -> can be TLE
    // -> using two multisets low + high 
    // when querying the median: low.rbegin() ~ O(1)
    multiset<ll> low, high;

    // Build a data structure to insert + delete the elements from two multisets
    // Most importantly, the implementation of "balance" is to help keep the size of low is equal
    // or greater than at most 1 than the size of high for valid querying
    auto balance = [&](){
        while(low.size() > high.size() + 1){ // different more than 1
            ll out = *low.rbegin();
            low.erase(prev(low.end()));
            high.insert(out);
        }

        while(low.size() < high.size()){
            ll out = *high.begin();
            high.erase(high.begin());
            low.insert(out);
        }
    };

    auto insert = [&](ll x){
        if(low.empty() || x <= *low.rbegin()) low.insert(x);
        else high.insert(x);
        balance();
    };
    auto erase = [&](ll x){
        auto it = low.find(x);
        if(it != low.end()) low.erase(it);
        else high.erase(high.find(x));
        balance();
    };
   

    vector<ll> ans; 
    // first k elements
    for(ll i = 0; i < k; i++) insert(a[i]);

    // Sliding window
    for(ll i = k; i < n; i++){
        ll out = a[i - k];
        ll in = a[i];

        ans.push_back(*low.rbegin()); // query the median in O(1)

        erase(out);
        insert(in);
    }
    ans.push_back(*low.rbegin()); // Median of final window
    for(auto &x : ans) cout << x << " ";
}