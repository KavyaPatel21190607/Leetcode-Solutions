class Solution {
public:
    int minMutation(string start, string end, vector<string>& bank) {
        unordered_set<string> b(bank.begin(), bank.end());
        if (!b.count(end)) return -1;
        queue<pair<string, int>> q;
        q.push({start, 0});
        unordered_set<string> vis{start};
        string g = "ACGT";
        while (!q.empty()) {
            string s = q.front().first;
            int d = q.front().second;
            q.pop();
            if (s == end) return d;
            for (int i = 0; i < (int)s.size(); i++) {
                char o = s[i];
                for (char c : g) {
                    if (c == o) continue;
                    s[i] = c;
                    if (b.count(s) && !vis.count(s)) { vis.insert(s); q.push({s, d + 1}); }
                }
                s[i] = o;
            }
        }
        return -1;
    }
};