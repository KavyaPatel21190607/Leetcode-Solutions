class Solution {
public:
    string countAndSay(int n) {
        string curr = "1";

        for (int step = 2; step <= n; ++step) {
            string next;
            next.reserve(curr.size() * 2);

            int i = 0;
            int len = static_cast<int>(curr.size());

            while (i < len) {
                char ch = curr[i];
                int j = i + 1;
                while (j < len && curr[j] == ch) {
                    ++j;
                }

                int count = j - i;
                next.push_back(static_cast<char>('0' + count));
                next.push_back(ch);
                i = j;
            }

            curr = std::move(next);
        }

        return curr;
    }
};