class Solution {
    TreeNode* build(vector<int>& a, int l, int r) {
        if (l > r) return nullptr;
        int m = l + (r - l) / 2;
        TreeNode* n = new TreeNode(a[m]);
        n->left = build(a, l, m - 1);
        n->right = build(a, m + 1, r);
        return n;
    }
public:
    TreeNode* sortedArrayToBST(vector<int>& a) {
        return build(a, 0, (int)a.size() - 1);
    }
};