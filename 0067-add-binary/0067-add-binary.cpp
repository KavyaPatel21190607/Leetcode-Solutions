class Solution {
public:
    string addBinary(string a, string b) {
        string r;
        int i = (int)a.size() - 1, j = (int)b.size() - 1, c = 0;
        while (i >= 0 || j >= 0 || c) {
            int s = c;
            if (i >= 0) s += a[i--] - '0';
            if (j >= 0) s += b[j--] - '0';
            r += char('0' + s % 2);
            c = s / 2;
        }
        reverse(r.begin(), r.end());
        return r;
    }
};