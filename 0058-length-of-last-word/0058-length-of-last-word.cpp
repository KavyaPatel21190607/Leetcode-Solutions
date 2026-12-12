class Solution {
public:
    int lengthOfLastWord(string s) {
        int i = static_cast<int>(s.size()) - 1;
        int length = 0;

        // Skip trailing spaces at the end of the string
        while (i >= 0 && s[i] == ' ') {
            i--;
        }

        // Count characters of the last word
        while (i >= 0 && s[i] != ' ') {
            length++;
            i--;
        }

        return length;
    }
};