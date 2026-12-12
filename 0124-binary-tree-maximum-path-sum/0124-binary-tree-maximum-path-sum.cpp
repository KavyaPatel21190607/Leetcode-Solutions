class Solution {
private:
    int bestSum = INT_MIN;

    // Returns the maximum path sum starting at `node` and going down into at most one child
    int maxDownGain(TreeNode* node) {
        if (node == nullptr) {
            return 0;
        }

        // Negative branch sums should be discarded (0 = take neither child)
        int leftGain = max(0, maxDownGain(node->left));
        int rightGain = max(0, maxDownGain(node->right));

        // Path turning through `node` (may include left child, right child, both, or neither)
        int throughNode = node->val + leftGain + rightGain;
        if (throughNode > bestSum) {
            bestSum = throughNode;
        }

        // Parent can only extend along one single branch from `node`
        return node->val + max(leftGain, rightGain);
    }

public:
    int maxPathSum(TreeNode* root) {
        bestSum = INT_MIN;
        maxDownGain(root);
        return bestSum;
    }
};