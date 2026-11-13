class Solution {
public:
    long long countNonDecreasingSubarrays(vector<int>& nums, int k) {
        int n = nums.size();
        int LOG = 17;

        vector<int> nxt(n, n), st;
        vector<long long> pref(n + 1, 0);

        for (int i = 0; i < n; i++)
            pref[i + 1] = pref[i] + nums[i];

        for (int i = n - 1; i >= 0; i--) {
            while (!st.empty() && nums[st.back()] <= nums[i])
                st.pop_back();

            if (!st.empty())
                nxt[i] = st.back();

            st.push_back(i);
        }

        vector<vector<int>> up(LOG + 1, vector<int>(n, n));
        vector<vector<long long>> sum(LOG + 1, vector<long long>(n, 0));

        for (int i = 0; i < n; i++) {
            up[0][i] = nxt[i];
            sum[0][i] = 1LL * nums[i] * (nxt[i] - i);
        }

        for (int j = 1; j <= LOG; j++) {
            for (int i = 0; i < n; i++) {
                int mid = up[j - 1][i];
                if (mid < n) {
                    up[j][i] = up[j - 1][mid];
                    sum[j][i] = sum[j - 1][i] + sum[j - 1][mid];
                } else {
                    up[j][i] = n;
                    sum[j][i] = sum[j - 1][i];
                }
            }
        }

        auto cost = [&](int l, int r) -> long long {
            long long mxSum = 0;
            int p = l;
            int bound = r + 1;

            for (int j = LOG; j >= 0; j--) {
                if (p < n && up[j][p] <= bound) {
                    mxSum += sum[j][p];
                    p = up[j][p];
                }
            }

            if (p < bound)
                mxSum += 1LL * nums[p] * (bound - p);

            return mxSum - (pref[r + 1] - pref[l]);
        };

        long long ans = 0;

        for (int r = 0; r < n; r++) {
            int lo = 0, hi = r;

            while (lo < hi) {
                int mid = lo + (hi - lo) / 2;

                if (cost(mid, r) <= k)
                    hi = mid;
                else
                    lo = mid + 1;
            }

            ans += r - lo + 1;
        }

        return ans;
    }
};