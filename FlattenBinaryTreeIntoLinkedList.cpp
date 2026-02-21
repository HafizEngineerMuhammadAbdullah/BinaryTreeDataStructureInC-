#include <climits>
#include <iostream>
#include <vector>
using namespace std;
// create a class called Node for Binary Tree
class Node {
public:
  int data;
  Node *left;
  Node *right;

  // create a constructor for Node class
  Node(int data) {
    this->data = data;
    this->left = this->right = NULL;
  }
};

// method to build a binary tree from the given preOrder vector
static int idx = -1;
Node *buildTree(vector<int> &preOrder) {
  idx++; // update the idx to traverse the preOrder vector

  // base case
  if (preOrder[idx] == -1) {
    return NULL;
  }

  // create a newNode called it root
  Node *root = new Node(preOrder[idx]);
  // recursively call for the left subtree of a binary tree to build the left
  // subtree
  root->left = buildTree(preOrder);
  // recursively call for right subtree of a binary tree to build the right
  // subtree
  root->right = buildTree(preOrder);
  // return the current node address of the tree
  return root;
}

static Node *nextRight = NULL;
void flattenBtToLL(Node *root) {
  // Base case
  if (root == NULL)
    return;
  // recursivley call for the right subtree to flatten right subtree firstly
  // 1. Flatten the right subtree first
  flattenBttoLL(root->right);
  // recursivley call for the left subtree to flatten left subtree secondly
  // 2. Flatten the left subtree second
  flattenBttoLL(root->left);
  // 3. Transformation step
  root->left =
      NULL; // Point current node's right to the previously processed node
  root->right =
      nextRight;    // Binary tree nodes must have left as NULL in a linked list
  nextRight = root; // Update the 'next' node to be the current one
}

int main() {
  cout << "\n \t \t \t \t \t \t Program to Flatten a Binary Tree Into Linked "
          "List!"
       << endl;
  cout << "\n \t \t \t \t \t "
          "\t------------------------------------------------------------------"
          "---"
       << endl;
  vector<int> preOrder = {1, 2, 4, -1, -1, 5, -1, -1, 3, -1, 6, -1, -1};
  Node *root = buildTree(preOrder);
  flattenBtToLL(root);
  cout << endl;
  return 0;
}