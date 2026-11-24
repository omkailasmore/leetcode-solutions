#include <algorithm>
#include <numeric>
#include <vector>

class Solution {
public:
    int maxLength(std::vector<int>& nums) {
        int n = nums.size();
        int best = 0;

        // For nums[i] <= 10, max LCM is 2520 and max GCD is 10,
        // so gcd * lcm can never exceed 25200.
        int max_val = *std::max_element(nums.begin(), nums.end());
        long long total_lcm = 1;
        for (int x : nums) {
            total_lcm = std::lcm(total_lcm, (long long)x);
        }
        long long limit = total_lcm * max_val;

        for (int i = 0; i < n; ++i) {
            long long prod = 1;
            int g = 0;
            long long l = 1;

            for (int j = i; j < n; ++j) {
                prod *= nums[j];
                if (prod > limit) {
                    break;
                }
                g = std::gcd(g, nums[j]);
                l = std::lcm(l, (long long)nums[j]);

                if (prod == l * g) {
                    best = std::max(best, j - i + 1);
                }
            }
        }

        return best;
    }
};
