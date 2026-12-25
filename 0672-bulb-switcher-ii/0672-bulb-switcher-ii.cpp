class Solution {
public:
    int flipLights(int n, int presses) {
        n = min(n, 3);
        if (presses == 0) return 1;
        if (presses == 1) {
            int ans[] = {2, 3, 4};
            return ans[n - 1];
        }
        if (presses == 2) {
            int ans[] = {2, 4, 7};
            return ans[n - 1];
        }
        int ans[] = {2, 4, 8};
        return ans[n - 1];
    }
};
