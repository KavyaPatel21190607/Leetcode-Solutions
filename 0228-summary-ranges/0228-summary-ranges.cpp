class Solution {
public:
    vector<string> summaryRanges(vector<int>& a) {
        vector<string> res;
        int n = a.size();
        for (int i = 0; i < n; ) {
            int j = i;
            while (j + 1 < n && (long long)a[j + 1] == (long long)a[j] + 1) j++;
            res.push_back(i == j ? to_string(a[i]) : to_string(a[i]) + "->" + to_string(a[j]));
            i = j + 1;
        }
        return res;
    }
};