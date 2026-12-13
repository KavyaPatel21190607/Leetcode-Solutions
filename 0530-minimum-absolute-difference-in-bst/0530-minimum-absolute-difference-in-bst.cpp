class Solution {
    int best = INT_MAX;
    TreeNode* prev = nullptr;
    void in(TreeNode* r) {
        if (!r) return;
        in(r->left);
        if (prev) best = min(best, r->val - prev->val);
        prev = r;
        in(r->right);
    }
public:
    int getMinimumDifference(TreeNode* root) {
        in(root);
        return best;
    }
};