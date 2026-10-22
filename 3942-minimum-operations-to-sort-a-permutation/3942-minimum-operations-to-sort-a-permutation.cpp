class Solution {
public:
    int minOperations(vector<int>& nums) {
        int n = nums.size();
        int zero = -1;
        for (int i = 0; i < n; ++i) {
            if (nums[i] == 0) {
                zero = i;
                break;
            }
        }

        auto check = [&](int step) {
            for (int i = 1; i < n; ++i) {
                int prev = (zero + (i - 1) * step + n) % n;
                int curr = (zero + i * step + n) % n;
                if (nums[prev] > nums[curr]) return false;
            }
            return true;
        };

        int ans = 1e9;
        
        // Check if increasing order is achievable
        if (check(1)) {
            ans = min(ans, zero);
            ans = min(ans, n - zero + 2);
        }
        
        // Check if decreasing order (followed by reversal) is achievable
        if (check(-1)) {
            ans = min(ans, zero + 2);
            ans = min(ans, n - zero);
        }

        return ans == 1e9 ? -1 : ans;
    }
};
