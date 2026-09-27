class Solution {
public:
    bool isValid(std::string s) {
        std::stack<char> st;
        
        for (char c : s) {
            // Push the corresponding closing bracket onto the stack
            if (c == '(') {
                st.push(')');
            } else if (c == '{') {
                st.push('}');
            } else if (c == '[') {
                st.push(']');
            } else {
                // If it's a closing bracket, check if it matches the top of the stack
                if (st.empty() || st.top() != c) {
                    return false;
                }
                st.pop();
            }
        }
        
        return st.empty();
    }
};