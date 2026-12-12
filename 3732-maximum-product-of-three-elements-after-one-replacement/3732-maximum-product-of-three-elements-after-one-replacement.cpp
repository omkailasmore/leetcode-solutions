#include <vector>
#include <algorithm>

using namespace std;

class Solution {
public:
    long long maxProduct(vector<int>& nums) {
        sort(nums.begin(), nums.end());
        int n = nums.size();
        const long long LIMIT = 100000;
        
        long long twoLargest = 1LL * nums[n - 1] * nums[n - 2] * LIMIT;
        long long twoSmallest = 1LL * nums[0] * nums[1] * LIMIT;
        long long extremes = 1LL * nums[0] * nums[n - 1] * (-LIMIT);
        
        return max({twoLargest, twoSmallest, extremes});
    }
};
