class Solution {
public:
    vector<string> letterCombinations(string digits) {
        if (digits.empty()) return {};

        static constexpr array<const char*, 10> keypad = {
            "",     // 0
            "",     // 1
            "abc",  // 2
            "def",  // 3
            "ghi",  // 4
            "jkl",  // 5
            "mno",  // 6
            "pqrs", // 7
            "tuv",  // 8
            "wxyz"  // 9
        };

        size_t total = 1;
        for (char d : digits) {
            total *= (d == '7' || d == '9') ? 4 : 3;
        }

        vector<string> ans;
        ans.reserve(total);
        ans.emplace_back("");

        for (char d : digits) {
            const char* letters = keypad[d - '0'];
            vector<string> next;
            next.reserve(ans.size() * ((d == '7' || d == '9') ? 4 : 3));

            for (const string& prefix : ans) {
                for (const char* p = letters; *p != '\0'; ++p) {
                    next.push_back(prefix + *p);
                }
            }

            ans = std::move(next);
        }

        return ans;
    }
};