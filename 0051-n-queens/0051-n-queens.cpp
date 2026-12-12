class Solution {
private:
    void backtrack(
        int row,
        int n,
        uint32_t cols,
        uint32_t d1,
        uint32_t d2,
        vector<string>& board,
        vector<vector<string>>& ans
    ) {
        if (row == n) {
            ans.push_back(board);
            return;
        }

        const uint32_t fullMask = (1u << n) - 1;
        uint32_t avail = fullMask & ~(cols | d1 | d2);

        while (avail != 0) {
            uint32_t bit = avail & -avail;
            int col = __builtin_ctz(bit);

            board[row][col] = 'Q';
            // Shift d1 left and d2 right when moving down to row + 1
            backtrack(
                row + 1,
                n,
                cols | bit,
                (d1 | bit) << 1,
                (d2 | bit) >> 1,
                board,
                ans
            );
            board[row][col] = '.';

            avail ^= bit;
        }
    }

public:
    vector<vector<string>> solveNQueens(int n) {
        vector<vector<string>> ans;
        vector<string> board(n, string(n, '.'));
        backtrack(0, n, 0u, 0u, 0u, board, ans);
        return ans;
    }
};