#include <algorithm>
#include <vector>

using namespace std;

class Solution {
public:
    int countPyramids(vector<vector<int>>& grid) {
        int m = grid.size(), n = grid[0].size();
        int ans = 0;

        vector<vector<int>> dp(m, vector<int>(n, 0));
        for (int r = m - 1; r >= 0; --r) {
            for (int c = 0; c < n; ++c) {
                if (grid[r][c] == 0) continue;
                if (r + 1 < m && c > 0 && c + 1 < n) {
                    dp[r][c] = 1 + min({dp[r + 1][c - 1], dp[r + 1][c], dp[r + 1][c + 1]});
                } else {
                    dp[r][c] = 1;
                }
                if (dp[r][c] > 1) {
                    ans += dp[r][c] - 1;
                }
            }
        }

        dp.assign(m, vector<int>(n, 0));
        for (int r = 0; r < m; ++r) {
            for (int c = 0; c < n; ++c) {
                if (grid[r][c] == 0) continue;
                if (r > 0 && c > 0 && c + 1 < n) {
                    dp[r][c] = 1 + min({dp[r - 1][c - 1], dp[r - 1][c], dp[r - 1][c + 1]});
                } else {
                    dp[r][c] = 1;
                }
                if (dp[r][c] > 1) {
                    ans += dp[r][c] - 1;
                }
            }
        }

        return ans;
    }
};
