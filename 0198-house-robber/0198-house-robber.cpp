class Solution {
public:
    int rob(vector<int>& a) {
        int prev = 0, cur = 0;
        for (int x : a) {
            int nx = max(cur, prev + x);
            prev = cur; cur = nx;
        }
        return cur;
    }
};