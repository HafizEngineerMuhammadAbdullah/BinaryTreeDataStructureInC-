#include <climits>
#include <iostream>
#include <vector>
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
static int ans = 0;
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
  // determine the current node diameter value and assign it to ans variable
  ans = max(leftHt + rightHt, ans);
  return max(leftHt, rightHt) + 1;
}

// function that determine the Diameter of a binary tree and return it
// The Diameter of a Binary Tree is the length of longest path between any two
// nodes(leave nodes)
// The Diameter of a Binary Tree is the number of nodes on the longest path
// between any two end nodes in the tree. The Diameter of a Binary Tree may or
// may not pass through the root node. The Diameter of a Binary Tree is also
// known as the width of a Binary Tree. The Diameter of a Binary Tree can be
// calculated by finding the maximum of the following three values:
// 1. Diameter of the left subtree
// 2. Diameter of the right subtree
// 3. Height of the left subtree + Height of the right subtree + 1 (for the current node)
// Time Complexity: O(N) where N is the number of nodes in the binary tree. This is because we visit each node once to calculate its height and update the diameter.
// Space Complexity: O(H) where H is the height of the binary tree. This is because of the recursive call stack used to calculate the height of the tree. In the worst case, when the tree is skewed, the height can be equal to the number of nodes, resulting in O(N) space complexity.
int diameterOfBinaryTree(Node *root) {
  // Base Case:
  // if root has a value 'NULL' return 0
  if (root == NULL) {
    return 0;
  }
  // call/invoke the height function
  height(root);

  return ans;
}
int main() {
  cout << "\n \t \t \t Program to Optimized the Finding of the Diameter of a "
          "Binary Tree Using Parallel Approach "
          ":..."
       << endl;
  cout << "\n \t \t \t=========="
          "======================================================================"
          "=============="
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