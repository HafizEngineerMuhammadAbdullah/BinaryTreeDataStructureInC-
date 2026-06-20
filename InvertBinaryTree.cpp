/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode() : val(0), left(nullptr), right(nullptr) {}
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
 *     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left),
 * right(right) {}
 * };
 */
class Solution {
public:
    // Time Complexity: O(n) — every node is visited exactly once.
    // Space Complexity: O(h) — due to the recursion stack, where h is the
    // height of the tree.
    TreeNode* invertTree(TreeNode* root) {
        // BASE CASE :
        if (root == nullptr) {
            return nullptr;
        }
        // swap completely the left & right subtree
        swap(root->left, root->right);

        // Recursively call for the left subtree to invert the left
        // subtree(outsiders)
        if (root->left) {
            root->left = invertTree(root->left);
        }
        // Recursively call for the right subtree to invert the right
        // subtree(insiders)
        if (root->right) {
            root->right = invertTree(root->right);
        }

        return root; // return the modified child's root
    }
};