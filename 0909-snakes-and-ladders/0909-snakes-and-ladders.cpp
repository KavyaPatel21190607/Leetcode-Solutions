class Solution {
public:
    int snakesAndLadders(vector<vector<int>>& board) {
        int n = board.size();
        auto get = [&](int s) {
            int r = (s - 1) / n, c = (s - 1) % n;
            int row = n - 1 - r;
            int col = (r % 2 == 0) ? c : n - 1 - c;
            return board[row][col];
        };
        vector<int> dist(n * n + 1, -1);
        queue<int> q;
        q.push(1); dist[1] = 0;
        while (!q.empty()) {
            int s = q.front(); q.pop();
            if (s == n * n) return dist[s];
            for (int d = 1; d <= 6 && s + d <= n * n; d++) {
                int nx = s + d;
                int v = get(nx);
                if (v != -1) nx = v;
                if (dist[nx] == -1) { dist[nx] = dist[s] + 1; q.push(nx); }
            }
        }
        return -1;
    }
};