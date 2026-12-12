class Solution {
public:
    vector<string> fullJustify(vector<string>& words, int maxWidth) {
        const int n = static_cast<int>(words.size());
        vector<string> ans;
        int i = 0;

        while (i < n) {
            int j = i;
            int wordChars = 0;

            // Greedily pack words [i .. j - 1] with at least 1 space between adjacent words
            while (j < n) {
                int minSpacesNeeded = j - i;
                int nextLen = wordChars + static_cast<int>(words[j].size()) + minSpacesNeeded;
                if (nextLen > maxWidth) {
                    break;
                }
                wordChars += static_cast<int>(words[j].size());
                ++j;
            }

            const int numWords = j - i;
            const int gaps = numWords - 1;
            const bool isLastLine = (j == n);

            string line;
            line.reserve(maxWidth);

            if (isLastLine || gaps == 0) {
                // Left-justified: single space between words, remaining spaces padded on right
                for (int k = i; k < j; ++k) {
                    if (k > i) {
                        line.push_back(' ');
                    }
                    line.append(words[k]);
                }
                line.append(maxWidth - static_cast<int>(line.size()), ' ');
            } else {
                // Fully justified: distribute totalSpaces evenly, extra spaces go to leftmost gaps
                const int totalSpaces = maxWidth - wordChars;
                const int baseSpaces = totalSpaces / gaps;
                const int extraSpaces = totalSpaces % gaps;

                for (int k = i; k < j; ++k) {
                    line.append(words[k]);
                    if (k < j - 1) {
                        int slotIdx = k - i;
                        int spacesHere = baseSpaces + (slotIdx < extraSpaces ? 1 : 0);
                        line.append(spacesHere, ' ');
                    }
                }
            }

            ans.push_back(std::move(line));
            i = j;
        }

        return ans;
    }
};