class Solution {
public:
    void setZeroes(vector<vector<int>>& m) {
        int R = m.size(), C = m[0].size();
        bool r0 = false, c0 = false;
        for (int j = 0; j < C; j++) if (m[0][j] == 0) r0 = true;
        for (int i = 0; i < R; i++) if (m[i][0] == 0) c0 = true;
        for (int i = 1; i < R; i++)
            for (int j = 1; j < C; j++)
                if (m[i][j] == 0) m[i][0] = m[0][j] = 0;
        for (int i = 1; i < R; i++)
            for (int j = 1; j < C; j++)
                if (m[i][0] == 0 || m[0][j] == 0) m[i][j] = 0;
        if (r0) for (int j = 0; j < C; j++) m[0][j] = 0;
        if (c0) for (int i = 0; i < R; i++) m[i][0] = 0;
    }
};