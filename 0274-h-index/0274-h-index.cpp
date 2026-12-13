class Solution {
public:
    int hIndex(vector<int>& c) {
        int n = c.size();
        vector<int> b(n + 1, 0);
        for (int x : c) b[min(x, n)]++;
        int total = 0;
        for (int i = n; i >= 0; i--) {
            total += b[i];
            if (total >= i) return i;
        }
        return 0;
    }
};