class Solution {
private:
    void buildPaths(
        const string& word,
        const string& beginWord,
        const unordered_map<string, vector<string>>& parents,
        vector<string>& current,
        vector<vector<string>>& results
    ) const {
        if (word == beginWord) {
            vector<string> path(current.rbegin(), current.rend());
            results.push_back(std::move(path));
            return;
        }

        auto it = parents.find(word);
        if (it == parents.end()) {
            return;
        }

        for (const string& prev : it->second) {
            current.push_back(prev);
            buildPaths(prev, beginWord, parents, current, results);
            current.pop_back();
        }
    }

public:
    vector<vector<string>> findLadders(string beginWord, string endWord, vector<string>& wordList) {
        unordered_set<string> dict(wordList.begin(), wordList.end());
        if (dict.find(endWord) == dict.end()) {
            return {};
        }

        // Remove beginWord from dict so we never loop back to level 0
        dict.erase(beginWord);

        unordered_map<string, vector<string>> parents;
        unordered_set<string> levelSet{beginWord};
        bool foundEnd = false;

        while (!levelSet.empty() && !foundEnd) {
            unordered_set<string> nextLevelSet;

            // Erase current level words from dict after processing the whole level
            // so multiple words in the same BFS level can share a child on shortest paths
            for (const string& word : levelSet) {
                dict.erase(word);
            }

            for (const string& word : levelSet) {
                string candidate = word;
                const int len = static_cast<int>(candidate.size());

                for (int i = 0; i < len; ++i) {
                    const char orig = candidate[i];
                    for (char ch = 'a'; ch <= 'z'; ++ch) {
                        if (ch == orig) {
                            continue;
                        }
                        candidate[i] = ch;

                        if (dict.find(candidate) != dict.end()) {
                            nextLevelSet.insert(candidate);
                            parents[candidate].push_back(word);
                            if (candidate == endWord) {
                                foundEnd = true;
                            }
                        }
                    }
                    candidate[i] = orig;
                }
            }

            levelSet = std::move(nextLevelSet);
        }

        if (!foundEnd) {
            return {};
        }

        vector<vector<string>> results;
        vector<string> current{endWord};
        buildPaths(endWord, beginWord, parents, current, results);
        return results;
    }
};