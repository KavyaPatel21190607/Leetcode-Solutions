class Solution {
private:
    int countRow(int row, int n, uint32_t cols, uint32_t d1, uint32_t d2, uint32_t fullMask) const noexcept {
        if (row == n) {
            return 1;
        }

        int total = 0;
        uint32_t avail = fullMask & ~(cols | d1 | d2);

        while (avail != 0) {
            uint32_t bit = avail & -avail;
            total += countRow(
                row + 1,
                n,
                cols | bit,
                (d1 | bit) << 1,
                (d2 | bit) >> 1,
                fullMask
            );
            avail ^= bit;
        }

        return total;
    }

public:
    int totalNQueens(int n) {
        if (n <= 0) {
            return 0;
        }
        if (n == 1) {
            return 1;
        }

        const uint32_t fullMask = (1u << n) - 1;
        int halfCount = 0;

        // Place first queen in left half of row 0: [0 .. n/2 - 1]
        for (int col = 0; col < n / 2; ++col) {
            uint32_t bit = 1u << col;
            halfCount += countRow(1, n, bit, bit << 1, bit >> 1, fullMask);
        }

        int ans = halfCount * 2;

        // For odd n, mirror symmetry does not cover the exact center column n / 2
        if (n & 1) {
            int midCol = n / 2;
            uint32_t bit = 1u << midCol;
            ans += countRow(1, n, bit, bit << 1, bit >> 1, fullMask);
        }

        return ans;
    }
};