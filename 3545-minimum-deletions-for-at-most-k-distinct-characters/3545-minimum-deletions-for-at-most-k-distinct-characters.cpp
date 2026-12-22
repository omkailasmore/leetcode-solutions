class Solution {
public:
    int minDeletion(string s, int k) {
        vector<int> freq(26, 0);
        for (char c : s) {
            freq[c - 'a']++;
        }

        vector<int> counts;
        for (int f : freq) {
            if (f > 0) counts.push_back(f);
        }

        if (static_cast<int>(counts.size()) <= k) return 0;

        sort(counts.begin(), counts.end());
        int to_remove = static_cast<int>(counts.size()) - k;
        int deletions = 0;
        for (int i = 0; i < to_remove; ++i) {
            deletions += counts[i];
        }
        return deletions;
    }
};
