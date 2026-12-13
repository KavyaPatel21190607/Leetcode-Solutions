class Solution {
public:
    void gameOfLife(vector<vector<int>>& b) {
        int R = b.size(), C = b[0].size();
        for (int i = 0; i < R; i++)
            for (int j = 0; j < C; j++) {
                int live = 0;
                for (int di = -1; di <= 1; di++)
                    for (int dj = -1; dj <= 1; dj++) {
                        if (!di && !dj) continue;
                        int x = i + di, y = j + dj;
                        if (x >= 0 && x < R && y >= 0 && y < C && (b[x][y] == 1 || b[x][y] == 2)) live++;
                    }
                if (b[i][j] == 1 && (live < 2 || live > 3)) b[i][j] = 2;
                else if (b[i][j] == 0 && live == 3) b[i][j] = 3;
            }
        for (auto& row : b) for (int& v : row) v %= 2;
    }
};