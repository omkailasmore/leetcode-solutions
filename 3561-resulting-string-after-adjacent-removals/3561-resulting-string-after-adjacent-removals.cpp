#include <string>
#include <cmath>

class Solution {
public:
    std::string resultingString(std::string s) {
        std::string st;
        st.reserve(s.size()); // Pre-allocates memory to avoid reallocations
        
        for (char c : s) {
            if (!st.empty()) {
                int diff = std::abs(st.back() - c);
                if (diff == 1 || diff == 25) {
                    st.pop_back();
                    continue;
                }
            }
            st.push_back(c);
        }
        
        return st;
    }
};
