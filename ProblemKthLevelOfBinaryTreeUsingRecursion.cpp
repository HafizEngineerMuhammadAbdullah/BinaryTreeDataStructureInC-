#include <iostream>
#include <queue>
#include <vector>
using namespace std;
// create a class called Node
struct Node {
  int data;
  Node *left;
  Node *right;

  Node(int data) {
    this->data = data;
    this->left = this->right = NULL;
  }
};

// function that build a binary tree using preorder vector in the form of
// preorder traversal and return the root of the binary tree
Node *buildTree(vector<int> &preorder, int &idx) {
  idx++; // update the idx to traverse on the preorder vector

  if (idx >= preorder.size() || preorder[idx] == -1) {
    return NULL;
  }

  // create a new node with the data of the current index of the preorder vector
  Node *root = new Node(preorder[idx]);
  // recursively call for the left binary tree to build the left subtree of the
  // current root(node) of the binary tree
  root->left = buildTree(preorder, idx);
  // recursively call for the right binary tree to build the right subtree of
  // the current root(node) of the binary tree
  root->right = buildTree(preorder, idx);
  // return the address of current root(node) of a binary tree from the current
  // recursive level
  return root;
}

// function that print the kth level of a binary tree using level order
// traversal
void KthLevelOfBinaryTree(Node *root, int k) {
  //   Base Case: if the root of the binary tree is null then return from the
  //   function
  if (root == NULL) {
    return;
  }

  // if the value of k is equal to 1 then print the data of the current node and
  // return from the function
  if (k == 1) {
    cout << root->data << " ";
    return;
  }
  // recursively call for the left and right subtree of the current root(node)
  // of the binary tree with k decremented by 1
  KthLevelOfBinaryTree(root->left, k - 1);
  KthLevelOfBinaryTree(root->right, k - 1);
}
int main() {
  cout << "\n \t \t \t \t \t Program to Print the nodes of Kth Level of a "
          "Binary Tree using Recursion(DFS)..."
       << endl;
  cout << "\n \t \t \t \t \t===="
          "======================================================================"
          "====="
       << endl;
  vector<int> preorder{1, 2, 4, -1, -1, 5, -1, -1, 3, -1, -1};
  int idx{-1};
  Node *root = buildTree(preorder, idx);
  int k{3};
  cout << "The nodes of the " << k << "th level of the binary tree are: ";
  KthLevelOfBinaryTree(root, k);
  return 0;
}