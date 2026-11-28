class Solution {
public:
    int maximumSaleItems(vector<vector<int>>& items, int budget) {
        int n = items.size();

        long long minPrice = LLONG_MAX;

        vector<int> freq(n + 1, 0);

        for (auto& item : items) {
            freq[item[0]]++;
            minPrice = min(minPrice, (long long)item[1]);
        }

        vector<int> freeCount(n + 1, 0);

        for (int f = 1; f <= n; f++) {
            for (int j = f; j <= n; j += f) {
                freeCount[f] += freq[j];
            }

            freeCount[f]--;
        }

        vector<pair<long long, long long>> offers;

        for (auto& item : items) {
            int factor = item[0];
            long long price = item[1];

            if (price <= 2 * minPrice && freeCount[factor] > 0) {
                offers.push_back({price, freeCount[factor]});
            }
        }

        sort(offers.begin(), offers.end());

        long long remaining = budget;
        long long ans = 0;

        for (auto [price, count] : offers) {
            long long take = min(count, remaining / price);

            ans += 2 * take;
            remaining -= take * price;
        }

        ans += remaining / minPrice;

        return (int)ans;
    }
};
