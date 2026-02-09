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

// function that pritn the kth level of a binary tree using level order
// traversal
void kthLevelOfBinaryTree(Node *root, int k) {
  // if the root of the binary tree is null then return from the function
  if (root == NULL) {
    return;
  }

  queue<Node *> q;
  int count{1};
  // create a vector to store the nodes of the kth level of the binary tree
  vector<int> ans;
  q.push(root);
  q.push(NULL);

  // loop until the queue is empty
  while (q.size() > 0) {
    Node *curr = q.front();
    q.pop();

    // if the count is equal to k then push the data of the current node in the
    // ans vector
    if (count == k) {
      if (curr == NULL) {
        break;
      } else {
        ans.push_back(curr->data);
      }
    }

    // if the current node is null then check if the queue is empty or not if it
    // is not empty then push a null value in the queue and update the count
    // variable to keep track of the level of the binary tree
    if (curr == NULL) {
      if (!q.empty()) {
        q.push(NULL);
        count++;
        continue;
      } else {
        break;
      }
    }

    //push the left and right child of the current node in the queue if they are not null
    if (curr->left != NULL) {
      q.push(curr->left);
    }
    if (curr->right != NULL) {
      q.push(curr->right);
    }
  }

  // print the nodes of the kth level of the binary tree
  for (auto val : ans) {
    cout << val << " ";
  }
}
int main() { 
    cout << "\n \t \t Program to Print the nodes of Kth Level of a Binary Tree using Level Order Traversal(Iteration) BFS Approach..."
         << endl;
    cout << "\n \t \t================================================================================================================="
         << endl;
    vector<int> preorder{1, 2, 4, -1, -1, 5, -1, -1, 3, -1, -1};
    int idx{-1};
    Node *root = buildTree(preorder, idx);
    int k{3};
    cout << "The nodes of the " << k << "th level of the binary tree are: ";
    kthLevelOfBinaryTree(root, k);
    return 0; 
}