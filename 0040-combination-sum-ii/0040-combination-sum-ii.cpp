class Solution {
public:
    vector<vector<int>> combinationSum2(vector<int>& candidates, int target) {
        sort(candidates.begin(), candidates.end());

        vector<vector<int>> ans;
        vector<int> current;
        current.reserve(candidates.size());

        auto dfs = [&](auto& self, int start, int remaining) -> void {
            if (remaining == 0) {
                ans.push_back(current);
                return;
            }

            for (int i = start; i < static_cast<int>(candidates.size()); ++i) {
                if (i > start && candidates[i] == candidates[i - 1]) {
                    continue;
                }

                int val = candidates[i];
                if (val > remaining) {
                    break;
                }

                current.push_back(val);
                // Advance to i + 1 since each candidate element can be used only once
                self(self, i + 1, remaining - val);
                current.pop_back();
            }
        };

        dfs(dfs, 0, target);
        return ans;
    }
};