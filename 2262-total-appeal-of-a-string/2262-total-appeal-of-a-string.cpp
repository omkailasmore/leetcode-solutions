class Solution {
public:
    long long appealSum(string s) {
        long long total = 0;
        long long curr = 0;
        vector<int> last(26, -1);

        for (int i = 0; i < static_cast<int>(s.size()); ++i) {
            int c = s[i] - 'a';
            curr += i - last[c];
            total += curr;
            last[c] = i;
        }

        return total;
    }
};
