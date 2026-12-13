class Solution {
public:
vector<int> productExceptSelf(vector<int>& a) {
    int n = a.size();
    vector<int> res(n, 1);
    int p = 1;
    for (int i = 0; i < n; i++) { res[i] = p; p *= a[i]; }
    p = 1;
    for (int i = n - 1; i >= 0; i--) { res[i] *= p; p *= a[i]; }
    return res;
}
};