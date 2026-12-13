class Solution {
    int R, C;
    void dfs(vector<vector<char>>& b, int i, int j) {
        if (i < 0 || j < 0 || i >= R || j >= C || b[i][j] != 'O') return;
        b[i][j] = '#';
        dfs(b, i + 1, j); dfs(b, i - 1, j); dfs(b, i, j + 1); dfs(b, i, j - 1);
    }
public:
    void solve(vector<vector<char>>& b) {
        R = b.size(); C = b[0].size();
        for (int i = 0; i < R; i++) { dfs(b, i, 0); dfs(b, i, C - 1); }
        for (int j = 0; j < C; j++) { dfs(b, 0, j); dfs(b, R - 1, j); }
        for (auto& row : b)
            for (char& c : row) {
                if (c == 'O') c = 'X';
                else if (c == '#') c = 'O';
            }
    }
};