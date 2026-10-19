class Solution {
public:
    vector<int> targetIndices(vector<int>& nums, int target) {
        int smaller_count = 0;
        int target_count = 0;
        
        for (int num : nums) {
            if (num < target) {
                smaller_count++;
            } else if (num == target) {
                target_count++;
            }
        }
        
        vector<int> result;
        for (int i = 0; i < target_count; i++) {
            result.push_back(smaller_count + i);
        }
        
        return result;
    }
};
