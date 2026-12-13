class Solution {
    int dfs(TreeNode* r, int cur) {
        if (!r) return 0;
        cur = cur * 10 + r->val;
        if (!r->left && !r->right) return cur;
        return dfs(r->left, cur) + dfs(r->right, cur);
    }
public:
    int sumNumbers(TreeNode* root) { return dfs(root, 0); }
};