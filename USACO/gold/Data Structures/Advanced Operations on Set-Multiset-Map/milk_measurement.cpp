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
 * Problem: Milk Measurement
 * Contest: USACO 2017 December - Silver
 * Problem: 2
 * Link: https://usaco.org/index.php?page=viewproblem2&cpid=763
 *
 * Topics:
 *   - Sorted Maps
 *   - Frequency Map
 *   - Custom Comparator (Lambda Expression)
 *   - Chronological Simulation
 *   - Dynamic Leaderboard Maintenance
 *   - Local Updates
 *   - Sentinel Technique
 *
 * Approach:
 *   Sort all measurements in chronological order.
 *   Maintain two ordered maps:
 *
 *     - cow[id] = current milk production of cow id.
 *     - milk[output] = number of cows sharing that output.
 *
 *   The frequency map allows efficient retrieval of both
 *   the maximum milk production and the number of cows
 *   currently achieving that maximum.
 *
 * Key Observation:
 *   The display changes only when the set of cow IDs
 *   achieving the maximum milk production changes.
 *
 *   A change in maximum milk production does not necessarily
 *   imply a change in the display.
 *
 *   Since each measurement updates exactly one cow,
 *   we only need to maintain:
 *
 *     - at_top: whether the updated cow was previously at top.
 *     - next_top: whether the updated cow is currently at top.
 *     - cur_cnt: number of top cows before the update.
 *     - next_cnt: number of top cows after the update.
 *
 * State Transitions:
 *   1. Not Top -> Not Top:
 *      Display remains unchanged.
 *
 *   2. Not Top -> Top:
 *      Display changes.
 *
 *   3. Top -> Not Top:
 *      Display changes.
 *
 *   4. Top -> Top:
 *      Display changes if and only if the number of cows
 *      sharing the maximum output changes.
 *
 * Algorithm:
 *   1. Sort all measurements by day.
 *   2. Initialize every measured cow with production G.
 *   3. Add one sentinel cow representing all unmeasured cows.
 *   4. For each measurement:
 *      - Record the current maximum and its frequency.
 *      - Determine whether the updated cow is at top.
 *      - Decrease the frequency of its old production.
 *      - Update its production.
 *      - Increase the frequency of its new production.
 *      - Erase the old production if its frequency becomes 0.
 *      - Retrieve the new maximum and its frequency.
 *      - Compare the previous and current leaderboard states.
 *
 * Important Implementation Details:
 *   - milk.rbegin()->first gives the maximum milk production.
 *   - milk.rbegin()->second gives its frequency.
 *   - Remove map entries whose frequency becomes zero.
 *   - Initialize milk[G] = cow.size() + 1, not N.
 *   - The sentinel cow maintains the baseline production G
 *     throughout the entire simulation.
 *
 * Invariants:
 *   - cow[id] always stores the latest production of cow id.
 *   - milk[output] stores the frequency of that production,
 *     including the sentinel cow.
 *   - Every frequency stored in milk is strictly positive.
 *   - The sum of all frequencies equals cow.size() + 1.
 *
 * General Pattern:
 *   Dynamic Leaderboard Maintenance using two ordered maps:
 *     - Object ID -> Current Value
 *     - Current Value -> Frequency
 *
 *   Maintain aggregate information instead of explicitly
 *   storing and comparing the entire leaderboard.
 *
 * Time Complexity: O(N log N)
 * Space Complexity: O(N)
 */


 
// Struct to denote the information of a log
struct Log{
    ll day, id, change;
};
int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    freopen("measurement.in", "r", stdin); freopen("measurement.out", "w", stdout);

    ll n, g; cin >> n >> g;
    vector<Log> log(n);
    for(auto &l : log) cin >> l.day >> l.id >> l.change;
    
    //  Process the log in chronological order
    sort(log.begin(), log.end(), [](const Log &a , const Log &b){
        return a.day < b.day;
    });
    
    // Use 2 maps "cow" and "milk" to access information of a cow
    // cow[id] = g ~ milk output
    // milk[g] = cnt ~ number of cows sharing the same output g
    // Suppose that i is the highest output at the moment, Farmer John need to adjust
    // only when the number of that output (cnt) changes or a greater value than i appears
    map<ll, ll> cow;
    for(auto [day, id, change] : log) cow[id] = g;
    map<ll, ll> milk{{g, (ll)cow.size() + 1}}; // Initally, there are cow.size() + 1 cows sharing output g, +1 to represent cows not appearing in log

    ll ans = 0;
    for(auto [day, id, change] : log){
        ll output = cow[id]; // milk output of a cow before changing
        ll cur_cnt = milk.rbegin()->second; // current number of cows with highest milk output before changing
        ll cur_max = milk.rbegin()->first; // current highest output
        bool at_top = (output == cur_max); // check whether the current is at the top before changing
        
        cow[id] += change; // change in the output of a cow
        milk[output]--; // the number of cows sharing the same "output" in milk must decrease
        milk[cow[id]]++; // the number of cows possessing new output (cow[id] new) must increase
        
        if(milk[output] == 0) milk.erase(output); // no more cow sharing this output anymore

        // After change
        ll next_cnt = milk.rbegin()->second; // next number of cows with highest milk output after changing
        ll next_max = milk.rbegin()->first; // next highest output after changing
        bool next_top = (cow[id] == next_max); // check whether the cow after changing is at top

        // There are four cases:
        // 3 cases lead to adjustment: current top -> lose top next | current not top -> achieve the top next | current top -> next top (this needs considering)
        // 1 case left: not cur top -> not next top (no adjustment needed)
        if(at_top != next_top) ans++;
        else if(next_top && at_top && cur_cnt != next_cnt) ans++; // adjustment is needed only when the number of cows sharing the highest changes
    }
    cout << ans;
}