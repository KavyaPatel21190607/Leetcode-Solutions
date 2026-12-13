class Solution {
    void dfs(vector<vector<char>>& g, int i, int j) {
        if (i < 0 || j < 0 || i >= (int)g.size() || j >= (int)g[0].size() || g[i][j] != '1') return;
        g[i][j] = '0';
        dfs(g, i + 1, j); dfs(g, i - 1, j); dfs(g, i, j + 1); dfs(g, i, j - 1);
    }
public:
    int numIslands(vector<vector<char>>& g) {
        int cnt = 0;
        for (int i = 0; i < (int)g.size(); i++)
            for (int j = 0; j < (int)g[0].size(); j++)
                if (g[i][j] == '1') { cnt++; dfs(g, i, j); }
        return cnt;
    }
};