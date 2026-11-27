class Solution {
    public:
    int maximumSaleItems(vector<vector<int>>& items, int budget) {
        int n = items.size();
        vector<int> bonus(n, 0);

        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < n; ++j) {
                if (i != j && items[j][0] % items[i][0] == 0) {
                    ++bonus[i];
                }
            }
        }

        vector<int> dp(budget + 1, -1000000000);
        dp[0] = 0;

        int minPrice = INT_MAX;
        for (auto& item : items) {
            minPrice = min(minPrice, item[1]);
        }

        for (int i = 0; i < n; ++i) {
            int price = items[i][1];
            int value = 1 + bonus[i];

            for (int cost = budget; cost >= price; --cost) {
                dp[cost] = max(dp[cost], dp[cost - price] + value);
            }
        }

        int ans = 0;
        for (int cost = 0; cost <= budget; ++cost) {
            if (dp[cost] >= 0) {
                ans = max(ans, dp[cost] + (budget - cost) / minPrice);
            }
        }

        return ans;
    }
};