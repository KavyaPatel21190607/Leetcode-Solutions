class Solution {
private:
    int largestRectangleInRow(const vector<int>& heights, vector<int>& st) const {
        const int n = static_cast<int>(heights.size());
        long long best = 0;

        st.clear();
        st.push_back(-1);

        for (int i = 0; i <= n; ++i) {
            const int cur = (i == n) ? 0 : heights[i];

            while (st.back() != -1 && heights[st.back()] > cur) {
                const int h = heights[st.back()];
                st.pop_back();
                const int width = i - st.back() - 1;
                best = max(best, static_cast<long long>(h) * width);
            }

            st.push_back(i);
        }

        return static_cast<int>(best);
    }

public:
    int maximalRectangle(vector<vector<char>>& matrix) {
        if (matrix.empty() || matrix[0].empty()) {
            return 0;
        }

        const int rows = static_cast<int>(matrix.size());
        const int cols = static_cast<int>(matrix[0].size());

        vector<int> heights(cols, 0);
        vector<int> st;
        st.reserve(cols + 1);

        int maxArea = 0;

        for (int r = 0; r < rows; ++r) {
            for (int c = 0; c < cols; ++c) {
                if (matrix[r][c] == '1') {
                    ++heights[c];
                } else {
                    heights[c] = 0;
                }
            }

            maxArea = max(maxArea, largestRectangleInRow(heights, st));
        }

        return maxArea;
    }
};