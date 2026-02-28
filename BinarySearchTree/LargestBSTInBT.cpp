#include <climits>
#include <iostream>
#include <limits>
using namespace std;
// definition of the node of the binary tree
class Node {
public:
  int data;
  Node *left;
  Node *right;

  Node(int data) : data(data), left(nullptr), right(nullptr) {}
  // Recursive destructor
  ~Node() {
    delete left;  // Recursively deletes left subtree
    delete right; // Recursively deletes right subtree
  }
};
// class to store the information of every node of the binary tree
class Info {
public:
  int min;
  int max;
  int size;

  Info(int min, int max, int size) : min(min), max(max), size(size) {}
};

Info largestBSTInBT(Node *root) {
  // Base Case :
  if (root == nullptr) {
    return Info(INT_MAX, INT_MIN, 0);
  }
  // object that store the information of left subtree
  Info left = largestBSTInBT(root->left);
  // object that store the information of right subtree
  Info right = largestBSTInBT(root->right);

  // check if the current root node is a valid BST or nor
  // For a node to be part of a BST:
  // Its value must be greater than the maximum value in its left subtree.
  // Its value must be smaller than the minimum value in its right subtree.
  if (root->data < right.min && root->data > left.max) {
    int currMin = min(root->data, left.min);
    int currMax = max(root->data, right.max);
    int currSize = left.size + right.size + 1;
    return Info(currMin, currMax, currSize);
  }
  return Info(INT_MIN, INT_MAX, max(left.size, right.size));
}
// Function to find the largest BST in a binary tree
int largestBST(Node *root) {
  Info info = largestBSTInBT(root);
  return info.size;
}

int main() {
  cout << "\n \t \t \t \t \t \t \t Program to Find the Largest BST in a Binary "
          "Tree:..."
       << endl;
  cout << "\n \t \t \t \t \t \t "
          "\t====================================================="
       << endl;
  Node *root = new Node(10);
  root->left = new Node(5);
  root->right = new Node(15);
  root->left->left = new Node(1);
  root->left->right = new Node(8);
  root->right->right = new Node(7);

  cout << "Size of Largest  Binary Search Tree(BST) in Binary Tree(BT) is : "
       << largestBST(root) << endl;

  // Clean up memory
  delete root;
}