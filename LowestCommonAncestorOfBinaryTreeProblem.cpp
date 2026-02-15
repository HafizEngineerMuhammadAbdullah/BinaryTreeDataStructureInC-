#include <iostream>
#include <vector>
using namespace std;
// create a structure for TreeNode
struct TreeNode {
  int data;
  TreeNode *left;
  TreeNode *right;
  // create a parameterized constructor for TreeNode class
  TreeNode(int data) {
    this->data = data;
    this->left = nullptr;
    this->right = nullptr;
  }
};

// function to build a binary tree from a given preorder traversal
TreeNode *buildTree(vector<int> &preorder, int &index) {
  index++;// if the index is out of bounds or the current value is -1, return nullptr
  if (index >= preorder.size() || preorder[index] == -1) {
    return nullptr;
  }
  // create a new TreeNode with the current value and recursively build the left and right subtrees
  TreeNode *root = new TreeNode(preorder[index]);
  root->left = buildTree(preorder, index);
  root->right = buildTree(preorder, index);
  // return the root of the binary tree
  return root;
}
// function prototype
TreeNode *lowestCommonAncestor(TreeNode *root, TreeNode *p, TreeNode *q);
int main() {
  cout
      << "\n \t \t \t \t \t \t Lowest Common Ancestor of Binary Tree Problem..."
      << endl;
  cout << "\n \t \t \t \t \t "
          "\t==================================================="
       << endl;
  // Build the binary tree
  vector<int> preorder = {3,  5,  6, -1, -1, 2,  7, -1, -1, 4,
                          -1, -1, 1, 0,  -1, -1, 8, -1, -1};
  int index = -1;
  TreeNode *root = buildTree(preorder, index);
  TreeNode *p = root->left;  // Node with value 5
  TreeNode *q = root->right; // Node with value 1
  TreeNode *lca = lowestCommonAncestor(root, p, q);
  if (lca != nullptr) {
    cout << "Lowest Common Ancestor of " << p->data << " and " << q->data
         << " is: " << lca->data << endl;
  } else {
    cout << "Lowest Common Ancestor does not exist." << endl;
  }
}

TreeNode *lowestCommonAncestor(TreeNode *root, TreeNode *p, TreeNode *q) {
    // Base Case:
    // if the root is null then return null because we have reached the end of a path   
  if (root == nullptr) {
    return nullptr;
  }

  // check either the root and p val or root and q val are equal if so then
  // return root from the current recursive level
  if (root->data == p->data || root->data == q->data) {
    return root;
  }

  // recursively call for the left subtree to search  either the p or q node
  TreeNode *leftLCA = lowestCommonAncestor(root->left, p, q);
  // recursively call for the right subtree to search  either the p or q node
  TreeNode *rightLCA = lowestCommonAncestor(root->right, p, q);

  // if both left and right LCA comes out is valid then return the root
  // from the function because the current node is the first node whose subtree
  // has both p and q node
  if (leftLCA && rightLCA) {
    return root;
  } else if (leftLCA != nullptr) {//else return the left LCA
    return leftLCA;
  } else {
    return rightLCA;//else return the right LCA
  }
}