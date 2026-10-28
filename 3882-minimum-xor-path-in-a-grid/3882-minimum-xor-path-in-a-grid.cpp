
class Solution {
public:
    int minCost(vector<vector<int>>& grid) {
        int m = grid.size();
        int n = grid[0].size();

        const int MAX_XOR = 1024;
        vector<bitset<MAX_XOR>> dp(n);

        dp[0].set(0);

        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                bitset<MAX_XOR> cur;

                for (int x = 0; x < MAX_XOR; x++) {
                    if (dp[j][x] ||
                        (j > 0 && dp[j - 1][x])) {
                        cur.set(x ^ grid[i][j]);
                    }
                }

                dp[j] = cur;
            }
        }

        for (int x = 0; x < MAX_XOR; x++) {
            if (dp[n - 1][x]) {
                return x;
            }
        }

        return -1;
    }
};
