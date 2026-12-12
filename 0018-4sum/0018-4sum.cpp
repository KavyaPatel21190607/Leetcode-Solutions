class Solution {
public:
    vector<vector<int>> fourSum(vector<int>& nums, int target) {
        vector<vector<int>> ans;
        int n = static_cast<int>(nums.size());
        if (n < 4) return ans;

        sort(nums.begin(), nums.end());
        long long targetLL = static_cast<long long>(target);

        for (int i = 0; i < n - 3; ++i) {
            if (i > 0 && nums[i] == nums[i - 1]) continue;

            // Prune when even the smallest possible 4-element sum exceeds target
            long long minSumI = static_cast<long long>(nums[i]) + nums[i + 1] + nums[i + 2] + nums[i + 3];
            if (minSumI > targetLL) break;

            // Skip i when even the largest possible 4-element sum with nums[i] is below target
            long long maxSumI = static_cast<long long>(nums[i]) + nums[n - 3] + nums[n - 2] + nums[n - 1];
            if (maxSumI < targetLL) continue;

            for (int j = i + 1; j < n - 2; ++j) {
                if (j > i + 1 && nums[j] == nums[j - 1]) continue;

                long long minSumJ = static_cast<long long>(nums[i]) + nums[j] + nums[j + 1] + nums[j + 2];
                if (minSumJ > targetLL) break;

                long long maxSumJ = static_cast<long long>(nums[i]) + nums[j] + nums[n - 2] + nums[n - 1];
                if (maxSumJ < targetLL) continue;

                int left = j + 1;
                int right = n - 1;
                long long need = targetLL - static_cast<long long>(nums[i]) - nums[j];

                while (left < right) {
                    long long twoSum = static_cast<long long>(nums[left]) + nums[right];

                    if (twoSum == need) {
                        ans.push_back({nums[i], nums[j], nums[left], nums[right]});
                        ++left;
                        --right;

                        while (left < right && nums[left] == nums[left - 1]) ++left;
                        while (left < right && nums[right] == nums[right + 1]) --right;
                    } else if (twoSum < need) {
                        ++left;
                    } else {
                        --right;
                    }
                }
            }
        }

        return ans;
    }
};