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
mt19937_64 randomized(chrono::steady_clock::now().time_since_epoch().count());
uniform_int_distribution<ll>dst(1, MOD - 1);
const ll MAX_N = 1e6 + 5;
const ll MAX_SZ = 2e5 + 5;
/*
 * Problem: Convention II
 * Contest: USACO 2018 December - Silver
 * Problem 2
 * Link: https://usaco.org/index.php?page=viewproblem2&cpid=859
 *
 * Topics:
 *   - Priority Queue (Two Min Heaps)
 *   - Event-Driven Simulation
 *   - Priority Scheduling
 *   - Custom Comparators
 *   - Functors (Function Objects)
 *   - Dynamic Candidate Selection
 *
 * Key Observations:
 *   - The current time T increases monotonically.
 *
 *   - A cow becomes eligible for selection when:
 *         arrival[i] <= T
 *
 *   - Among all waiting cows, the cow with the highest
 *     seniority must be selected first.
 *     Lower input index corresponds to higher seniority.
 *
 *   - Once a cow starts eating, it cannot be interrupted
 *     until its entire eating duration has elapsed.
 *
 *   - If no cow is waiting, we can skip idle time by
 *     jumping directly to the next arrival time:
 *         T = max(T, next_arrival)
 *
 * Approach:
 *   1. Maintain two priority queues:
 *
 *      PQ1: Upcoming cows, ordered by minimum arrival time.
 *      PQ2: Waiting cows, ordered by minimum index
 *           (highest seniority).
 *
 *   2. Initially, insert all cows into PQ1.
 *
 *   3. While at least one priority queue is non-empty:
 *        - Skip idle time if PQ2 is empty.
 *        - Transfer all cows with arrival <= T
 *          from PQ1 into PQ2.
 *        - Extract the highest-seniority cow from PQ2.
 *        - Update the maximum waiting time:
 *              ans = max(ans, T - cow.arrival)
 *        - Advance the current time:
 *              T += cow.duration
 *
 *   4. Return the maximum waiting time.
 *
 * Invariants:
 *   - Each unprocessed cow belongs to exactly one heap.
 *   - Before selection, PQ2 contains all unprocessed
 *     cows whose arrival times are <= T.
 *   - Each cow is transferred from PQ1 to PQ2 exactly
 *     once and processed exactly once.
 *   - The simulation terminates only when both heaps
 *     are empty.
 *
 * Complexity:
 *   - Time:  O(N log N)
 *   - Space: O(N)
 *
 * General Pattern:
 *   When a monotonically increasing state determines
 *   candidate eligibility, while a separate attribute
 *   determines candidate priority, maintain two heaps:
 *
 *   Upcoming Candidates -> Available Candidates -> Process
 *        (Eligibility)         (Priority)
 *
 * Related Problem:
 *   - LeetCode 502: IPO
 *
 * Note:
 *   Unlike IPO, this problem is primarily a simulation
 *   rather than a greedy optimization problem, since
 *   the selection rule is explicitly specified.
 */



// struct Cow to contain information about a cow
struct Cow{
    ll i; // seniority ~ lower index, higher seniority
    ll a, t;
};

// Functor (Function Object) for priority queue 1
struct cmp_arrival{
    bool operator()(const Cow &a, const Cow &b) const{
        return a.a > b.a;
    }
};

// Functor for priority queue 2
struct cmp_seniority{
    bool operator()(const Cow &a, const Cow &b) const{
        return a.i > b.i;
    }
};
int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    freopen("convention2.in", "r", stdin);
    freopen("convention2.out", "w", stdout);
    ll n; cin >> n;
    vector<Cow> cow;
    for(ll i = 0; i < n; i++){
        ll a, t; cin >> a >> t;
        cow.push_back({i, a, t});
    }

    // Approach: 2 Priority Queues
    // Observation: The first priority queue (pq1) sort cows based on their arrivals
    // The second priority queue to transfer all waiting cow from pq1 to it, sorting
    // the cows on the condition of seniority
    // *** Define a cow is waiting when its arrival time <= T (current time)
    ll T = 0; // current time
    priority_queue<Cow, vector<Cow>, cmp_arrival> pq; // priority queue 1
    priority_queue<Cow, vector<Cow>, cmp_seniority> available; // priority queue 2

    // Push all cows into pq1
    for(auto &x : cow) pq.push(x);

    // Start processing
    ll ans = 0;
    while(!pq.empty() || !available.empty()){
        // Skip the idle time
        if(available.empty()) T = max(T, pq.top().a);

        // Transfer to priority queue 2 ~ unlock all cows that have arrived
        while(!pq.empty() && pq.top().a <= T){
            available.push(pq.top());
            pq.pop();
        }

        // Select the cow with highest seniority
        auto cur = available.top();
        available.pop(); // remove

        // Update max waiting time
        ans = max(ans, T - cur.a);

        // Update current time
        T += cur.t;
    }
    cout << ans;
}

