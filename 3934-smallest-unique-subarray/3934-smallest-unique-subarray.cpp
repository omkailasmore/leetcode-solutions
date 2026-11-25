#include <vector>
#include <unordered_map>
#include <cstdint>

using namespace std;

class Solution {
public:
    int smallestUniqueSubarray(vector<int>& nums) {
        int n = nums.size();
        const long long base1 = 100003, mod1 = 1000000007;
        const long long base2 = 100019, mod2 = 1000000009;

        vector<long long> pow1(n + 1, 1), pow2(n + 1, 1);
        for (int i = 1; i <= n; ++i) {
            pow1[i] = (pow1[i - 1] * base1) % mod1;
            pow2[i] = (pow2[i - 1] * base2) % mod2;
        }

        auto hasUniqueOfLen = [&](int k) -> bool {
            long long h1 = 0, h2 = 0;
            for (int i = 0; i < k; ++i) {
                h1 = (h1 * base1 + nums[i]) % mod1;
                h2 = (h2 * base2 + nums[i]) % mod2;
            }

            unordered_map<uint64_t, int> counts;
            counts.reserve(n - k + 1);

            auto pack = [](long long a, long long b) -> uint64_t {
                return (static_cast<uint64_t>(a) << 32) | static_cast<uint64_t>(b);
            };

            counts[pack(h1, h2)]++;
            long long p1 = pow1[k - 1], p2 = pow2[k - 1];

            for (int i = k; i < n; ++i) {
                long long out_val = nums[i - k];
                long long in_val = nums[i];

                h1 = ((h1 - (out_val * p1) % mod1 + mod1) * base1 + in_val) % mod1;
                h2 = ((h2 - (out_val * p2) % mod2 + mod2) * base2 + in_val) % mod2;
                counts[pack(h1, h2)]++;
            }

            for (const auto& [hash_val, freq] : counts) {
                if (freq == 1) return true;
            }
            return false;
        };

        int lo = 1, hi = n, ans = n;
        while (lo <= hi) {
            int mid = lo + (hi - lo) / 2;
            if (hasUniqueOfLen(mid)) {
                ans = mid;
                hi = mid - 1;
            } else {
                lo = mid + 1;
            }
        }
        return ans;
    }
};
