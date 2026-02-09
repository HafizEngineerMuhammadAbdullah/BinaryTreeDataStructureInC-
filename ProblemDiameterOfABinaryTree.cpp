#include <iostream>
#include <vector>
#include <climits>
using namespace std;

// create a class for Node
struct Node {
  int data;
  Node *left;
  Node *right;

  // create a constructor for Node class
  Node(int data) {
    this->data = data;
    this->left = this->right = NULL;
  }
};

// function that build a binary tree
Node *buildTree(vector<int> &preorder, int &idx) {
  idx++;
  if (idx >= preorder.size() || preorder[idx] == -1) {
    return NULL;
  }

  // create a node call it root
  Node *root = new Node(preorder[idx]);
  // recursively call for the left subtree to build the left subtree  of a
  // current root(node) of binary tree
  root->left = buildTree(preorder, idx);
  // recursively call for the right subtree to build the right subtree  of a
  // current root(node) of binary tree
  root->right = buildTree(preorder, idx);
  // return current root node
  return root;
}

void postOrder(Node *root) {
  // Base Case:
  // if root has a value 'NULL' return simply the control from here
  if (root == NULL) {
    return;
  }

  // recursively call for the left subtree of a binary tree
  postOrder(root->left);
  // recursively call for the right subtree of a binary tree
  postOrder(root->right);
  // print the root node value
  cout << root->data << " ";
}
// function to determine the height of a binary tree
int height(Node *root) {
  // Base Case:
  // if root has a value 'NULL' return 0
  if (root == NULL) {
    return 0;
  }

  // recursively call for the left subtree to calculate height for the left
  // subtree
  int leftHt = height(root->left);
  // recursively call for the right subtree to calculate height for the right
  // subtree
  int rightHt = height(root->right);
  return max(leftHt, rightHt) + 1;
}

// function that determine the Diameter of a binary tree and return it
// The Diameter of a Binary Tree is the length of longest path between any two
// nodes(leave nodes)
// Time Complexity: O(N^2) where N is the number of nodes in the binary tree. This is because for each node, we calculate the height of its left and right subtrees, which takes O(N) time in the worst case, and we do this for all N nodes.
// Space Complexity: O(H) where H is the height of the binary tree. This is because of the recursive call stack used to calculate the height of the tree. In the worst case, when the tree is skewed, the height can be equal to the number of nodes, resulting in O(N) space complexity.
int diameterOfBinaryTree(Node *root) {
  // Base Case:
  // if root has a value 'NULL' return 0 
  if (root == NULL) {
    return 0;
  }

  // recursively call left subtree to calculate the diameter for the left
  // subtree
  int leftDiameter = diameterOfBinaryTree(root->left);
  // recursively call right subtree to calculate the diameter for the right
  // subtree
  int rightDiameter = diameterOfBinaryTree(root->right);
  // determine the current root diameter by recursively call for left and right
  // subtree to determine firstly the height of left and right subtree and sum
  // of it
  int currDiameter = height(root->left) + height(root->right);
  // comparing and finding the length of longest path between any two
  // nodes(leave nodes)
  return max(currDiameter, max(leftDiameter, rightDiameter));
}
int main() {
  cout << "\n \t \t \t \t \t \t Program to Find the Diameter of a binary Tree "
          ":..."
       << endl;
  cout << "\n \t \t \t \t \t "
          "\t======================================================"
       << endl;
  vector<int> preorder = {1, 2, -1, -1, 3, 4, -1, -1, 5, -1, -1};
  int idx = -1;
  Node *root = buildTree(preorder, idx);

  postOrder(root);
  cout << endl;
  cout << "The Diameter of a binary tree is given by: ..." << endl;
  cout << diameterOfBinaryTree(root);
  return 0;
}