class Solution {
public:
    vector<int> findSubstring(string s, vector<string>& words) {
        vector<int> ans;
        if (s.empty() || words.empty()) {
            return ans;
        }

        const int n = static_cast<int>(s.size());
        const int wordCount = static_cast<int>(words.size());
        const int wordLen = static_cast<int>(words[0].size());
        const int windowLen = wordCount * wordLen;

        if (n < windowLen) {
            return ans;
        }

        unordered_map<string_view, int> target;
        target.reserve(words.size() * 2);
        for (const string& w : words) {
            ++target[w];
        }

        string_view sv(s);

        for (int offset = 0; offset < wordLen; ++offset) {
            unordered_map<string_view, int> seen;
            seen.reserve(words.size() * 2);

            int left = offset;
            int matched = 0;

            for (int right = offset; right + wordLen <= n; right += wordLen) {
                string_view word = sv.substr(right, wordLen);

                auto it = target.find(word);
                if (it == target.end()) {
                    // Unrecognized word breaks any valid concatenation starting at or before right
                    seen.clear();
                    matched = 0;
                    left = right + wordLen;
                    continue;
                }

                ++seen[word];
                ++matched;

                // Shrink from left while this word appears more times than allowed
                while (seen[word] > it->second) {
                    string_view leftWord = sv.substr(left, wordLen);
                    --seen[leftWord];
                    --matched;
                    left += wordLen;
                }

                if (matched == wordCount) {
                    ans.push_back(left);

                    // Slide left forward by one word to keep looking for overlapping matches
                    string_view leftWord = sv.substr(left, wordLen);
                    --seen[leftWord];
                    --matched;
                    left += wordLen;
                }
            }
        }

        return ans;
    }
};