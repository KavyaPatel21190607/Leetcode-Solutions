class Solution {
public:
    vector<string> generateParenthesis(int n) {
        vector<string> ans;
        string current;
        current.reserve(2 * n);

        auto backtrack = [&](auto& self, int openCount, int closeCount) -> void {
            if (static_cast<int>(current.size()) == 2 * n) {
                ans.push_back(current);
                return;
            }

            if (openCount < n) {
                current.push_back('(');
                self(self, openCount + 1, closeCount);
                current.pop_back();
            }

            if (closeCount < openCount) {
                current.push_back(')');
                self(self, openCount, closeCount + 1);
                current.pop_back();
            }
        };

        backtrack(backtrack, 0, 0);
        return ans;
    }
};