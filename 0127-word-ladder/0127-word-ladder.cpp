class Solution {
public:
    int ladderLength(string beginWord, string endWord, vector<string>& wordList) {
        unordered_set<string> dict(wordList.begin(), wordList.end());
        if (dict.find(endWord) == dict.end()) {
            return 0;
        }

        unordered_set<string> frontSet{beginWord};
        unordered_set<string> backSet{endWord};
        dict.erase(endWord);

        int steps = 1;

        while (!frontSet.empty() && !backSet.empty()) {
            // Always expand the smaller frontier to minimize branching
            if (frontSet.size() > backSet.size()) {
                swap(frontSet, backSet);
            }

            unordered_set<string> nextFront;
            nextFront.reserve(frontSet.size() * 2);

            for (const string& word : frontSet) {
                string candidate = word;
                const int len = static_cast<int>(candidate.size());

                for (int i = 0; i < len; ++i) {
                    const char orig = candidate[i];
                    for (char ch = 'a'; ch <= 'z'; ++ch) {
                        if (ch == orig) {
                            continue;
                        }
                        candidate[i] = ch;

                        if (backSet.find(candidate) != backSet.end()) {
                            return steps + 1;
                        }

                        if (dict.find(candidate) != dict.end()) {
                            nextFront.insert(candidate);
                            dict.erase(candidate);
                        }
                    }
                    candidate[i] = orig;
                }
            }

            frontSet = std::move(nextFront);
            ++steps;
        }

        return 0;
    }
};