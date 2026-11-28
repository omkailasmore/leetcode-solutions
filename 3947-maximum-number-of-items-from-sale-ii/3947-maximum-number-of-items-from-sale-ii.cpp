class Solution {
    public:
    long long maximumSaleItems(vector<vector<int>>& items, int budget) {
        int n = items.size();
        vector<int> freq(n + 1, 0);

        long long minPrice = LLONG_MAX;
        for (auto& item : items) {
            freq[item[0]]++;
            minPrice = min(minPrice, (long long)item[1]);
        }

        vector<int> divisibleCount(n + 1, 0);
        for (int f = 1; f <= n; ++f) {
            for (int multiple = f; multiple <= n; multiple += f) {
                divisibleCount[f] += freq[multiple];
            }
        }

        vector<pair<long long, long long>> groups;
        for (auto& item : items) {
            long long price = item[1];
            long long count = divisibleCount[item[0]] - 1;
            if (count > 0 && price < 2 * minPrice) {
                groups.push_back({price, count});
            }
        }

        sort(groups.begin(), groups.end());

        vector<long long> prefCount, prefCost;
        long long totalCount = 0, totalCost = 0;

        for (auto& [price, count] : groups) {
            totalCount += count;
            totalCost += price * count;
            prefCount.push_back(totalCount);
            prefCost.push_back(totalCost);
        }

        auto costForBonus = [&](long long q) {
            if (q == 0) return 0LL;

            int idx = lower_bound(prefCount.begin(), prefCount.end(), q) - prefCount.begin();
            long long previousCount = idx ? prefCount[idx - 1] : 0;
            long long previousCost = idx ? prefCost[idx - 1] : 0;

            return previousCost + (q - previousCount) * groups[idx].first;
        };

        auto canGet = [&](long long target) {
            long long bonusPurchases = min(target / 2, totalCount);
            long long cost = costForBonus(bonusPurchases);
            cost += (target - 2 * bonusPurchases) * minPrice;
            return cost <= budget;
        };

        long long low = 0, high = 2LL * budget / minPrice;

        while (low < high) {
            long long mid = low + (high - low + 1) / 2;
            if (canGet(mid)) {
                low = mid;
            } else {
                high = mid - 1;
            }
        }

        return low;
    }
};