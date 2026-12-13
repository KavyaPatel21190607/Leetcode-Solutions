class Solution {
    unordered_map<int,int> idx;
    int pi = 0;
    TreeNode* build(vector<int>& pre, int l, int r) {
        if (l > r) return nullptr;
        int v = pre[pi++];
        TreeNode* root = new TreeNode(v);
        int m = idx[v];
        root->left = build(pre, l, m - 1);
        root->right = build(pre, m + 1, r);
        return root;
    }
public:
    TreeNode* buildTree(vector<int>& preorder, vector<int>& inorder) {
        for (int i = 0; i < (int)inorder.size(); i++) idx[inorder[i]] = i;
        return build(preorder, 0, (int)inorder.size() - 1);
    }
};