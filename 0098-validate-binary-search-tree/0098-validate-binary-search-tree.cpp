class Solution {
    bool check(TreeNode* r, long long lo, long long hi) {
        if (!r) return true;
        if (r->val <= lo || r->val >= hi) return false;
        return check(r->left, lo, r->val) && check(r->right, r->val, hi);
    }
public:
    bool isValidBST(TreeNode* root) {
        return check(root, LLONG_MIN, LLONG_MAX);
    }
};