#include <vector>
#include <numeric>
#include <algorithm>

class Solution {
public:
    int sortableIntegers(std::vector<int>& nums) {
        int n = nums.size();
        int totalSum = 0;
        
        std::vector<int> divisors;
        for (int i = 1; i * i <= n; ++i) {
            if (n % i == 0) {
                divisors.push_back(i);
                if (i * i != n) {
                    divisors.push_back(n / i);
                }
            }
        }
        
        for (int k : divisors) {
            bool possible = true;
            int prevMax = -1e9;
            
            for (int start = 0; start < n; start += k) {
                int drops = 0;
                int minVal = 1e9;
                int maxVal = -1e9;
                
                for (int i = 0; i < k; ++i) {
                    int curr = nums[start + i];
                    int next = nums[start + (i + 1) % k];
                    
                    if (curr > next) {
                        drops++;
                    }
                    minVal = std::min(minVal, curr);
                    maxVal = std::max(maxVal, curr);
                }
                
                if (drops > 1) {
                    possible = false;
                    break;
                }
                
                if (minVal < prevMax) {
                    possible = false;
                    break;
                }
                
                prevMax = maxVal;
            }
            
            if (possible) {
                totalSum += k;
            }
        }
        
        return totalSum;
    }
};
