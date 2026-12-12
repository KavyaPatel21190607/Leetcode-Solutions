class Solution {
public:
    vector<vector<int>> combinationSum(vector<int>& candidates, int target) {
        sort(candidates.begin(), candidates.end());

        vector<vector<int>> ans;
        vector<int> current;
        current.reserve(target / max(1, candidates.front()) + 1);

        auto dfs = [&](auto& self, int start, int remaining) -> void {
            if (remaining == 0) {
                ans.push_back(current);
                return;
            }

            for (int i = start; i < static_cast<int>(candidates.size()); ++i) {
                int val = candidates[i];
                if (val > remaining) {
                    break;
                }

                current.push_back(val);
                // Pass i (not i + 1) because the same candidate can be reused unlimited times
                self(self, i, remaining - val);
                current.pop_back();
            }
        };

        dfs(dfs, 0, target);
        return ans;
    }
};