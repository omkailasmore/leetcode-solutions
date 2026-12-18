#include <vector>
#include <algorithm>

using namespace std;

class Solution {
public:
    long long minimumCost(vector<int>& nums, vector<int>& cost, int k) {
        int n = nums.size();
        vector<long long> pref_nums(n + 1, 0);
        vector<long long> pref_cost(n + 1, 0);

        for (int i = 0; i < n; ++i) {
            pref_nums[i + 1] = pref_nums[i] + nums[i];
            pref_cost[i + 1] = pref_cost[i] + cost[i];
        }

        vector<long long> dp(n + 1, 0);

        for (int i = n - 1; i >= 0; --i) {
            long long best = LLONG_MAX;
            for (int r = i; r < n; ++r) {
                long long first_cost = (pref_nums[r + 1] + k) * (pref_cost[r + 1] - pref_cost[i]);
                long long shift_cost = k * (pref_cost[n] - pref_cost[r + 1]);
                best = min(best, first_cost + dp[r + 1] + shift_cost);
            }
            dp[i] = best;
        }

        return dp[0];
    }
};
