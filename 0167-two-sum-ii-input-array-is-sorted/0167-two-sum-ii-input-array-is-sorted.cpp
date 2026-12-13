class Solution {
public:
    vector<int> twoSum(vector<int>& a, int target) {
        int l = 0, r = (int)a.size() - 1;
        while (l < r) {
            int s = a[l] + a[r];
            if (s == target) return {l + 1, r + 1};
            if (s < target) l++; else r--;
        }
        return {};
    }
};