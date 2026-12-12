class Solution {
public:
    int largestRectangleArea(vector<int>& heights) {
        const int n = static_cast<int>(heights.size());
        long long best = 0;

        vector<int> st;
        st.reserve(n + 1);
        st.push_back(-1);

        for (int i = 0; i <= n; ++i) {
            // Treat index n as a virtual bar of height 0 to flush remaining bars
            const int curHeight = (i == n) ? 0 : heights[i];

            while (st.back() != -1 && heights[st.back()] > curHeight) {
                const int h = heights[st.back()];
                st.pop_back();
                const int width = i - st.back() - 1;
                best = max(best, static_cast<long long>(h) * width);
            }

            st.push_back(i);
        }

        return static_cast<int>(best);
    }
};