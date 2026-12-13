class Solution {
public:
    int calculate(string s) {
        stack<long long> st;
        long long res = 0, num = 0;
        int sign = 1;
        for (char c : s) {
            if (isdigit(c)) num = num * 10 + (c - '0');
            else if (c == '+' || c == '-') {
                res += sign * num; num = 0;
                sign = (c == '+') ? 1 : -1;
            } else if (c == '(') {
                st.push(res); st.push(sign);
                res = 0; sign = 1;
            } else if (c == ')') {
                res += sign * num; num = 0;
                long long sg = st.top(); st.pop();
                long long prev = st.top(); st.pop();
                res = prev + sg * res;
            }
        }
        return (int)(res + sign * num);
    }
};