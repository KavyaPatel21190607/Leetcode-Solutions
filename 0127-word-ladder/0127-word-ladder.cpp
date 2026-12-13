class Solution {
public:
    int ladderLength(string begin, string end, vector<string>& wl) {
        unordered_set<string> dict(wl.begin(), wl.end());
        if (!dict.count(end)) return 0;
        queue<string> q;
        q.push(begin);
        dict.erase(begin);
        int steps = 1;
        while (!q.empty()) {
            int sz = q.size();
            while (sz--) {
                string s = q.front(); q.pop();
                if (s == end) return steps;
                for (int i = 0; i < (int)s.size(); i++) {
                    char o = s[i];
                    for (char c = 'a'; c <= 'z'; c++) {
                        s[i] = c;
                        if (dict.count(s)) { dict.erase(s); q.push(s); }
                    }
                    s[i] = o;
                }
            }
            steps++;
        }
        return 0;
    }
};