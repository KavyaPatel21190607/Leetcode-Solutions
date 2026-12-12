class Solution {
public:
    string intToRoman(int num) {
        static constexpr int values[] = {
            1000, 900, 500, 400,
            100,  90,  50,  40,
            10,   9,   5,   4,   1
        };
        static constexpr const char* symbols[] = {
            "M",  "CM", "D",  "CD",
            "C",  "XC", "L",  "XL",
            "X",  "IX", "V",  "IV", "I"
        };

        string ans;
        ans.reserve(15); // Max length for 1..3999 is 15 ("MMMDCCCLXXXVIII")

        for (int i = 0; i < 13 && num > 0; ++i) {
            while (num >= values[i]) {
                ans += symbols[i];
                num -= values[i];
            }
        }

        return ans;
    }
};