class Solution {
private:
    static constexpr uint16_t ALL_MASK = 0x1FF; // Bits 0..8 set for digits '1'..'9'

    uint16_t rows[9]{};
    uint16_t cols[9]{};
    uint16_t boxes[9]{};
    int emptyCount = 0;

    static inline int boxIndex(int r, int c) noexcept {
        return (r / 3) * 3 + (c / 3);
    }

    bool dfs(vector<vector<char>>& board) {
        if (emptyCount == 0) {
            return true;
        }

        // MRV heuristic: choose the empty cell with the fewest legal candidates
        int bestR = -1;
        int bestC = -1;
        uint16_t bestAvail = 0;
        int minChoices = 10;

        for (int r = 0; r < 9; ++r) {
            for (int c = 0; c < 9; ++c) {
                if (board[r][c] != '.') {
                    continue;
                }

                uint16_t used = rows[r] | cols[c] | boxes[boxIndex(r, c)];
                uint16_t avail = static_cast<uint16_t>(ALL_MASK & ~used);
                int choices = __builtin_popcount(static_cast<unsigned int>(avail));

                if (choices == 0) {
                    return false; // Dead end: empty cell has no valid digit
                }

                if (choices < minChoices) {
                    minChoices = choices;
                    bestR = r;
                    bestC = c;
                    bestAvail = avail;
                    if (choices == 1) {
                        goto found_cell; // Cannot have fewer than 1 candidate
                    }
                }
            }
        }

    found_cell:
        const int b = boxIndex(bestR, bestC);
        uint16_t mask = bestAvail;
        --emptyCount;

        while (mask != 0) {
            // Isolate lowest set bit: mask & -mask
            uint16_t bit = static_cast<uint16_t>(mask & static_cast<uint16_t>(-mask));
            int digit = __builtin_ctz(static_cast<unsigned int>(bit)); // 0..8 -> '1'..'9'

            board[bestR][bestC] = static_cast<char>('1' + digit);
            rows[bestR] |= bit;
            cols[bestC] |= bit;
            boxes[b] |= bit;

            if (dfs(board)) {
                return true;
            }

            // Backtrack and clear bit
            rows[bestR] &= static_cast<uint16_t>(~bit);
            cols[bestC] &= static_cast<uint16_t>(~bit);
            boxes[b] &= static_cast<uint16_t>(~bit);
            board[bestR][bestC] = '.';

            mask = static_cast<uint16_t>(mask ^ bit);
        }

        ++emptyCount;
        return false;
    }

public:
    void solveSudoku(vector<vector<char>>& board) {
        for (int r = 0; r < 9; ++r) {
            rows[r] = 0;
            cols[r] = 0;
            boxes[r] = 0;
        }
        emptyCount = 0;

        for (int r = 0; r < 9; ++r) {
            for (int c = 0; c < 9; ++c) {
                char ch = board[r][c];
                if (ch == '.') {
                    ++emptyCount;
                } else {
                    uint16_t bit = static_cast<uint16_t>(1u << (ch - '1'));
                    rows[r] |= bit;
                    cols[c] |= bit;
                    boxes[boxIndex(r, c)] |= bit;
                }
            }
        }

        dfs(board);
    }
};