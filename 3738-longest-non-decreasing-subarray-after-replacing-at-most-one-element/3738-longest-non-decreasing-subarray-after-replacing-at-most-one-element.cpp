class Solution {
public:
    int longestSubarray(vector<int>& nums) {
        int n = static_cast<int>(nums.size());
        if (n <= 2) return n;

        vector<int> left(n, 1), right(n, 1);

        for (int i = 1; i < n; ++i) {
            if (nums[i - 1] <= nums[i]) {
                left[i] = left[i - 1] + 1;
            }
        }

        for (int i = n - 2; i >= 0; --i) {
            if (nums[i] <= nums[i + 1]) {
                right[i] = right[i + 1] + 1;
            }
        }

        int ans = *max_element(left.begin(), left.end());
        ans = max(ans, 1 + right[1]);
        ans = max(ans, 1 + left[n - 2]);

        for (int i = 1; i < n - 1; ++i) {
            ans = max(ans, max(left[i - 1], right[i + 1]) + 1);
            if (nums[i - 1] <= nums[i + 1]) {
                ans = max(ans, left[i - 1] + right[i + 1] + 1);
            }
        }

        return ans;
    }
};
