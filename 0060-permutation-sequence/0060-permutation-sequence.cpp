class Solution {
public:
    string getPermutation(int n, int k) {
        int fact = 1;
        string digits;
        digits.reserve(n);

        for (int i = 1; i <= n; ++i) {
            fact *= i;
            digits.push_back(static_cast<char>('0' + i));
        }

        // Convert 1-based k to 0-based index
        --k;

        string ans;
        ans.reserve(n);

        for (int rem = n; rem >= 1; --rem) {
            fact /= rem;                 // Number of permutations starting with a single digit at this slot
            int idx = k / fact;          // Index of chosen digit in remaining available digits
            ans.push_back(digits[idx]);
            digits.erase(idx, 1);        // Remove chosen digit so each digit is used once
            k %= fact;                   // Remaining 0-based offset within the chosen block
        }

        return ans;
    }
};