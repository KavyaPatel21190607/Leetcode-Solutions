class Solution {
public:
    bool isValidSudoku(vector<vector<char>>& board) {
        uint16_t rows[9] = {0};
        uint16_t cols[9] = {0};
        uint16_t boxes[9] = {0};

        for (int r = 0; r < 9; ++r) {
            for (int c = 0; c < 9; ++c) {
                char ch = board[r][c];
                if (ch == '.') continue;

                int bit = 1 << (ch - '1');
                int boxIdx = (r / 3) * 3 + (c / 3);

                if ((rows[r] & bit) || (cols[c] & bit) || (boxes[boxIdx] & bit)) {
                    return false;
                }

                rows[r] |= bit;
                cols[c] |= bit;
                boxes[boxIdx] |= bit;
            }
        }

        return true;
    }
};