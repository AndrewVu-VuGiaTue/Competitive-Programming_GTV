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
 * Problem: Movie Festival II
 * Problem ID: CSES 1632
 * Platform: CSES Problem Set
 * Category: Sorting and Searching
 * Link: https://cses.fi/problemset/task/1632
 *
 * Topics:
 *   - Greedy Algorithm
 *   - Interval Scheduling
 *   - Multi-Resource Scheduling
 *   - Sorted Sets
 *   - Multiset
 *   - Dynamic Predecessor Queries
 *   - Custom Comparator (Lambda Expression)
 *   - Resource Allocation
 *
 * Approach:
 *   Apply two layers of greedy decisions to maximize
 *   the total number of movies watched by K people.
 *
 *   Maintain a multiset containing the availability
 *   of each person, represented by the ending time
 *   of their most recently assigned movie.
 *
 * Key Observations:
 *
 *   1. Earliest Ending Time Greedy:
 *      Process movies in increasing order of ending time
 *      to leave as much time as possible for future movies.
 *
 *   2. Latest Compatible Availability Greedy:
 *      For a movie starting at time a, select the person
 *      with the largest availability not exceeding a.
 *
 *      This preserves people with earlier availability
 *      for future movies that may have earlier start times.
 *
 *      Choosing the earliest available person instead
 *      may unnecessarily eliminate future opportunities.
 *
 * Algorithm:
 *   1. Sort all movies by ending time in ascending order.
 *
 *   2. Initialize a multiset with K occurrences of 0,
 *      representing K initially available people.
 *
 *   3. For each movie with starting time a and ending time b:
 *      - Find it = s.upper_bound(a).
 *      - If it == s.begin(), skip the movie because
 *        no person is available at its starting time.
 *      - Otherwise, decrement it to obtain the largest
 *        availability less than or equal to a.
 *      - Erase the selected person's old availability.
 *      - Insert b as their new availability.
 *      - Increment the answer.
 *
 * Important Implementation Details:
 *   - Sort by ending time, not starting time or duration.
 *   - No additional tie-breaking is required for movies
 *     sharing the same ending time.
 *   - Use multiset instead of set because multiple people
 *     may have identical availability.
 *   - upper_bound(a) returns the first element strictly
 *     greater than a, so decrementing the iterator gives
 *     the largest compatible availability.
 *   - Always check it != s.begin() before decrementing.
 *   - Use s.erase(it) to remove exactly one occurrence.
 *
 * Invariants:
 *   - The multiset always contains exactly K elements.
 *   - Each element represents one person's availability.
 *   - Movies assigned to the same person never overlap.
 *   - ans represents the total number of assigned movies.
 *
 * General Pattern:
 *   Multi-Resource Interval Scheduling:
 *   Maximize the number of non-overlapping tasks assigned
 *   to K identical resources using earliest-finish-time
 *   greedy and dynamic predecessor queries.
 *
 * Related Problems:
 *   - CSES 1629: Movie Festival
 *     (Single-Resource Interval Scheduling)
 *   - CSES 1091: Concert Tickets
 *     (Dynamic Predecessor Queries)
 *
 * Time Complexity: O(N log N + K log K + N log K)
 *                = O(N log N), since K <= N
 * Space Complexity: O(N + K)
 */

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll n, k; cin >> n >> k;
    vector<pll> time(n);
    for(auto &[start, end] : time) cin >> start >> end;

    // 2 layers of Greedy:
    // 1st: prioritize the film with ending time sooner -> leave more time for latter movies
    // 2nd: prioritize the people with largest finishing time (largest availability) that does not exceed the starting time of a film
    // For example, there're two people, one with finishing time 2 and one with 8
    // If a movie has a starting of 9, we prioritize match the second one first, leaving the first one for worse case
    // such as there is another movie starts at 3 -> the first one handles this

    // 1st Greedy layer
    sort(time.begin(), time.end(), [](const pll &a, const pll &b){
        return a.second < b.second;
    });

    // 2nd Greedy layer -> use a multiset to maintain the states of k people in case there are at least two people have the same availability
    multiset<ll> s;
    for(ll i = 0; i < k; i++) s.insert(0);

    // Start processing
    ll ans = 0;
    for(ll i = 0; i < n; i++){
        auto [start, end] = time[i];
        
        auto it = s.upper_bound(start); // Find the largest availability for the starting time of movie i
        if(it == s.begin()) continue; // there is no available state to watch this movie
        it--;
        s.erase(it); // delete current value to insert new state
        s.insert(end);
        ans++;
    }
    cout << ans;
}