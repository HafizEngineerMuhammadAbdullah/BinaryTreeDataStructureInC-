#include <iostream>
#include <map>
#include <queue>
#include <vector>
using namespace std;

class Node {
public:
  int data;
  Node *left;
  Node *right;

  Node(int data) {
    this->data = data;
    this->left = this->right = NULL;
  }
};

Node *buildTree(vector<int> preorder, int &idx) {
    idx++;// increment the index to access the next element in the preorder vector
  // Base Case:
  if (idx >= preorder.size() || preorder[idx] == -1) {
    return NULL;
  }

  //  create a root node
  Node *root = new Node(preorder[idx]);
  // recursively call for the left subtree to build left subtree of a binary
  // tree
  root->left = buildTree(preorder,idx);
  // recursively call for the right subtree to build right subtree of a binary
  // tree
  root->right = buildTree(preorder,idx);
  //   return the current node(root) of a binary tree from the current
  //   recursive(recursion) level
  return root;
}

void inOrder(Node *root) {
  // if we encounter a root value 'NULL' return simply the control from here
  if (root == NULL) {
    return;
  }
  // recursively call to traverse the binary tree for the left subtree
  inOrder(root->left);
  // print the current root(node) data
  cout << root->data << " ";
  // recursively call to traverse the binary tree for the right subtree
  inOrder(root->right);
}

// function to print the top view of a binary tree
// Time Complexity: O(NlogN) where N is the number of nodes in a binary tree
//Space Complexity: O(N) where N is the number of nodes in a binary tree
void topViewOfBinaryTree(Node *root) {
  if (root == NULL) {
    return;
  }
  // create a queue that store the pair of node and current Horizontal distance
  // (Node,HD)
  queue<pair<Node*, int>> q;
  // create a map that store the unique Horizontal  distance value and node->val
  // (HD,Node->data)
  map<int, int> map;
  q.push({root, 0});

  // loop until queue becomes empty
  while (q.size() > 0) {
    Node *curr = q.front().first;
    int currHd = q.front().second;
    q.pop();

    // if map does not contain the current horizontal distance value, then
    // insert the current horizontal distance and node->data into the map
    if (map.find(currHd) == map.end()) {//TC : O(logN) for map find() function
      map[currHd] = curr->data;
    }

    // push the left child of the current node into the queue with its
    // corresponding horizontal distance
    if (curr->left != NULL) {
      q.push({curr->left, currHd - 1});
    }
    // push the right child of the current node into the queue with its
    // corresponding horizontal distance
    if (curr->right != NULL) {
      q.push({curr->right, currHd + 1});
    }
  }

  // print the top view of a binary tree
  for (auto it : map) {
    cout << it.second << " ";
  }
}
int main() {
  cout << "\n \t \t \t \t \t \t Top View of a Binary Tree Problem..." << endl;
  cout << "\n \t \t \t \t \t \t=============================================="
       << endl;
  vector<int> preorder = {1, 2, 4, -1, -1, 5, -1, -1, 3, -1, 6, -1, -1};
  int idx = -1;
  Node *root = buildTree(preorder, idx);
  cout << "\nInorder Traversal of the given Binary Tree is: ";
  inOrder(root);
  cout << "\nTop View of the given Binary Tree is: ";
  topViewOfBinaryTree(root);
  cout << endl;
  return 0;
}