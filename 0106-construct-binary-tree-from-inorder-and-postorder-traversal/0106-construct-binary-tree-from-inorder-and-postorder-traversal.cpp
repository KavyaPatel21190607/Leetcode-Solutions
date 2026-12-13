class Solution {
    unordered_map<int,int> idx;
    int pi;
    TreeNode* build(vector<int>& post, int l, int r) {
        if (l > r) return nullptr;
        int v = post[pi--];
        TreeNode* root = new TreeNode(v);
        int m = idx[v];
        root->right = build(post, m + 1, r);
        root->left = build(post, l, m - 1);
        return root;
    }
public:
    TreeNode* buildTree(vector<int>& inorder, vector<int>& postorder) {
        for (int i = 0; i < (int)inorder.size(); i++) idx[inorder[i]] = i;
        pi = (int)postorder.size() - 1;
        return build(postorder, 0, (int)inorder.size() - 1);
    }
};