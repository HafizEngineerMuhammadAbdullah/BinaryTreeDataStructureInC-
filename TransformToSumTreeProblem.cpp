#include <iostream>
#include <vector>
using namespace std;

// create a class for BT call it TreeNode
struct TreeNode {
  int data;
  TreeNode *left;
  TreeNode *right;

  // create a parameterized constructor for TreeNode class
  TreeNode(int data) {
    this->data = data;
    this->left = this->right = NULL;
  }
};

// function that build the Binary Tree with the help of preorder vector
TreeNode *buildTree(vector<int> &preorder, int &idx) {
  idx++; // update the idx to traverse the whole preorder vector
  // Base Case:
  if (idx >= preorder.size() || preorder[idx] == -1) {
    return NULL;
  }
  TreeNode *root = new TreeNode(preorder[idx]);
  // recursively call for the left subtree to build the left subtree
  root->left = buildTree(preorder, idx);
  // recursively call for the right subtree to build the right subtree
  root->right = buildTree(preorder, idx);
  // return the current root(node) of a BT from the current recursive level
  return root;
}

void preOrder(TreeNode *root) {

  // Base Case :
  // if root has 'NULL' value simply return from the function
  if (root == NULL) {
    return;
  }
  // print the current root(node) value(data)
  cout << root->data << " ";
  // recursively call for the left subtree to traverse the left subtree firstly
  preOrder(root->left);
  // recursively call for the right subtree to traverse the right subtree
  // secondly
  preOrder(root->right);
}

// TC:O(n)
//SC:O(n)
int sumTree(TreeNode *root) {
  if (root == NULL) {
    return 0;
  }
  // recursively call for the left subtree to determine the left transform of
  // sumTree
  int leftSum = sumTree(root->left);
  // recursively call for the right subtree to determine the right transform of
  // sumTree
  int rightSum = sumTree(root->right);
  //  overwrite the root value to replace the root(node) value with the left
  //  subtree,right subtree and current node (root) sum
  root->data += leftSum + rightSum;
  // return the new node value
  return root->data;
}
int main() {
  cout << "\n \t \t \t \t \t Problem to Transform the Normal Plain Binary Tree "
          "into Sum Tree"
       << endl;
  cout << "\n \t \t \t \t \t=================================================="
       << endl;

  vector<int> preorder = {1, 2, -1, -1, 3, 4, -1, -1, 5, -1, -1};
  int idx = -1;
  TreeNode *root = buildTree(preorder, idx);

  cout << "Before Conversion : ";
  preOrder(root);
  cout << endl;

  int val = sumTree(root);
  cout << "Total Sum = " << val << endl;

  cout << val << endl;
  cout << "After Conversion : ";
  preOrder(root);
  cout << endl;
  return 0;
}