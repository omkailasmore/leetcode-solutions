class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        int n = s.length();
        int m = t.length();
        
        if (n > m) return false;
        
        vector<int> pref(n, m);
        int j = 0;
        for (int i = 0; i < n; ++i) {
            while (j < m && t[j] != s[i]) {
                j++;
            }
            if (j < m) {
                pref[i] = j;
                j++;
            } else {
                break;
            }
        }
        
        if (pref[n - 1] < m) return true;
        
        vector<int> suff(n, -1);
        j = m - 1;
        for (int i = n - 1; i >= 0; --i) {
            while (j >= 0 && t[j] != s[i]) {
                j--;
            }
            if (j >= 0) {
                suff[i] = j;
                j--;
            } else {
                break;
            }
        }
        
        for (int i = 0; i < n; ++i) {
            int left_bound = (i == 0) ? -1 : pref[i - 1];
            int right_bound = (i == n - 1) ? m : suff[i + 1];
            
            if (left_bound < m && right_bound > -1 && left_bound + 1 < right_bound) {
                return true;
            }
        }
        
        return false;
    }
};
