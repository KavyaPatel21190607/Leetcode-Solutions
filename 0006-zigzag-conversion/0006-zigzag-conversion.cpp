class Solution {
public:
    string convert(string s, int numRows) {
        if (numRows == 1 || numRows >= static_cast<int>(s.size())) {
            return s;
        }

        vector<string> rows(numRows);
        int currRow = 0;
        bool goingDown = false;

        for (char ch : s) {
            rows[currRow] += ch;

            // Bounce at top or bottom row
            if (currRow == 0 || currRow == numRows - 1) {
                goingDown = !goingDown;
            }

            currRow += goingDown ? 1 : -1;
        }

        string result;
        result.reserve(s.size());
        for (const string& row : rows) {
            result += row;
        }

        return result;
    }
};