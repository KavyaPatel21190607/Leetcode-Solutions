class Solution {
public:
    int lengthOfLongestSubstring(string s) {
        array<int, 256> lastIndex;
        lastIndex.fill(-1);

        int maxLen = 0;
        int left = 0;

        for (int right = 0; right < static_cast<int>(s.size()); right++) {
            unsigned char ch = static_cast<unsigned char>(s[right]);

            if (lastIndex[ch] >= left) {
                left = lastIndex[ch] + 1;
            }

            lastIndex[ch] = right;
            int currentLen = right - left + 1;
            if (currentLen > maxLen) {
                maxLen = currentLen;
            }
        }

        return maxLen;
    }
};