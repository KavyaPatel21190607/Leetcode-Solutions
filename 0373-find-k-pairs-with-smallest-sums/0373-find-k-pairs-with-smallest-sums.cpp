class Solution {
public:
    vector<vector<int>> kSmallestPairs(vector<int>& a, vector<int>& b, int k) {
        vector<vector<int>> res;
        typedef tuple<long long, int, int> T;
        priority_queue<T, vector<T>, greater<T>> pq;
        for (int i = 0; i < min((int)a.size(), k); i++)
            pq.push(T((long long)a[i] + b[0], i, 0));
        while (k-- > 0 && !pq.empty()) {
            T top = pq.top(); pq.pop();
            int i = get<1>(top), j = get<2>(top);
            res.push_back({a[i], b[j]});
            if (j + 1 < (int)b.size())
                pq.push(T((long long)a[i] + b[j + 1], i, j + 1));
        }
        return res;
    }
};