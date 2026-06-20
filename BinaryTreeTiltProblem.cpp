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

// tilt of a tree node is the absolute difference between all the left subtree
// node values & all the right subtree node values.Considering the if the left
// child of a node is a NULL node, count it to be zero , same rule will be apply
// to the right child
class Solution {
public:
  // calculate the sum of TreeNodes
  int sum(TreeNode *root) {
    if (root == nullptr) {
      return 0;
    }

    return sum(root->left) + sum(root->right) + root->val;
  }
  void findTiltOfBT(TreeNode *root, int &sumOfTilts) {
    // BASE CASE :
    if (root == nullptr) {
      return;
    }

    // Post Order Traversal
    findTiltOfBT(root->left, sumOfTilts);
    findTiltOfBT(root->right, sumOfTilts);
    // BACKTRACKING Steps
    // call sum for the left subtree of the current root node to sum all of
    // the left subtree nodes values
    int leftSum = sum(root->left);
    // call sum for the right subtree of the current root node to sum all of
    // the right subtree nodes values
    int rightSum = sum(root->right);
    // calculate the sum for every tree node
    sumOfTilts += abs(leftSum - rightSum);
  }
  int findTilt(TreeNode *root) {
    int sumOfTilts = 0;
    findTiltOfBT(root, sumOfTilts);
    return sumOfTilts;
  }
};