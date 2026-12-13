class Solution {
public:
    bool containsNearbyDuplicate(vector<int>& a, int k) {
        unordered_map<int, int> last;
        for (int i = 0; i < (int)a.size(); i++) {
            if (last.count(a[i]) && i - last[a[i]] <= k) return true;
            last[a[i]] = i;
        }
        return false;
    }
};