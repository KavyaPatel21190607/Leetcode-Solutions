class Solution {
private:
    int n = 0;
    const string* a = nullptr;
    const string* b = nullptr;
    // memo[i1][i2][len]: 0 = unknown, 1 = false, 2 = true
    int8_t memo[31][31][31];

    bool hasSameFreq(int i1, int i2, int len) const noexcept {
        int freq[26]{};
        for (int k = 0; k < len; ++k) {
            ++freq[(*a)[i1 + k] - 'a'];
            --freq[(*b)[i2 + k] - 'a'];
        }
        for (int c = 0; c < 26; ++c) {
            if (freq[c] != 0) {
                return false;
            }
        }
        return true;
    }

    bool dfs(int i1, int i2, int len) {
        int8_t& cached = memo[i1][i2][len];
        if (cached != 0) {
            return cached == 2;
        }

        if (len == 1) {
            bool ok = ((*a)[i1] == (*b)[i2]);
            cached = ok ? 2 : 1;
            return ok;
        }

        if (!hasSameFreq(i1, i2, len)) {
            cached = 1;
            return false;
        }

        for (int k = 1; k < len; ++k) {
            // Case 1: No swap -> s1[i1..i1+k-1] matches s2[i2..i2+k-1]
            // and s1[i1+k..i1+len-1] matches s2[i2+k..i2+len-1]
            if (dfs(i1, i2, k) && dfs(i1 + k, i2 + k, len - k)) {
                cached = 2;
                return true;
            }

            // Case 2: Swap -> s1[i1..i1+k-1] matches s2[i2+len-k..i2+len-1]
            // and s1[i1+k..i1+len-1] matches s2[i2..i2+len-k-1]
            if (dfs(i1, i2 + len - k, k) && dfs(i1 + k, i2, len - k)) {
                cached = 2;
                return true;
            }
        }

        cached = 1;
        return false;
    }

public:
    bool isScramble(string s1, string s2) {
        if (s1.size() != s2.size()) {
            return false;
        }
        n = static_cast<int>(s1.size());
        if (n == 0) {
            return true;
        }
        if (s1 == s2) {
            return true;
        }

        a = &s1;
        b = &s2;
        memset(memo, 0, sizeof(memo));

        return dfs(0, 0, n);
    }
};