class Solution {
public:
    int maxPoints(vector<vector<int>>& p) {
        int n = p.size();
        if (n <= 2) return n;
        int best = 2;
        for (int i = 0; i < n; i++) {
            map<pair<int, int>, int> m;
            int cur = 0;
            for (int j = i + 1; j < n; j++) {
                int dx = p[j][0] - p[i][0], dy = p[j][1] - p[i][1];
                int g = __gcd(abs(dx), abs(dy));
                dx /= g; dy /= g;
                if (dx < 0 || (dx == 0 && dy < 0)) { dx = -dx; dy = -dy; }
                cur = max(cur, ++m[{dx, dy}]);
            }
            best = max(best, cur + 1);
        }
        return best;
    }
};