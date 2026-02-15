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

//TC:O(n)
// SC:(1)
void MorrisInOrderTraversal(Node *root) {
  if (root == NULL)
    return;

  Node *curr = root;
  while (curr != NULL) {
    // check firstly that whether the left subtree exist for curr node or not
    if (curr->left == NULL) {
      // print the current value
      cout << curr->data << " ";
      // move the curr to it's right subtree as we have checked earlier that
      // curr left subtree has 'NULL'value means no left subtree exist for curr
      // node
      curr = curr->right;
    } else { // if left subtree exists
      // find the Inorder Predecessor firstly for the curr node
      // InOrder Predecessor=>right most node in the left subtree
      Node *IP = curr->left;
      while (IP->right != NULL && IP->right != curr) {
        IP = IP->right;
      }
      // if the IP right child has a 'NULL' value means the temporary thread
      // between curr node and IP node has not been created yet
      // so create the temporary connection(thread) firstly
      // Thread NOT created yet
      if (IP->right == NULL) {
        IP->right = curr;
        curr = curr->left;
      } else { // Thread already exists =>else the temporary connection has been created so we have to
        // destroy that temporary connection between curr node and IP by
        // pointing IP right child of that particular curr node to the NULL
        IP->right = NULL;
        cout << curr->data << " ";
        curr = curr->right;
      }
    }
  }
}

int main() {
  cout << "\n    Program to Traverse the Binary Tree in the form "
          "of  InorderTraversal(left->root->right) Using Iteration(Morris "
          "InOrder Traversal Logic)"
       << endl;
  cout << "\n====="
          "===================================================================="
          "==================================================================="
       << endl;
  vector<int> preOrder = {1, 2, 4, -1, -1, 5, -1, -1, 3, -1, 6, -1, -1};
  Node *root = buildTree(preOrder);
  cout << "\n \t \t \t \t \t Morris InOrder Traversal is given by : ..."
       << endl;
  MorrisInOrderTraversal(root);
  return 0;
}