#include <iostream>
#include <vector>
using namespace std;

// create a class called Node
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

Node *buildTree(vector<int> &preorder,int &idx) {
  idx++; // update the idx

  // if -1 found in the preorder sequence return NULL
  if (idx >= preorder.size() || preorder[idx] == -1) {
    return NULL;
  }

  // create a new Node and call it as root
  Node *root = new Node(preorder[idx]);
  // recursively call for the left subtree of a buildTree to build left subtree
  // of the current root(node)
  root->left = buildTree(preorder,idx);
  // recursively call for the right subtree of a buildTree to build right
  // subtree of the current root(node)
  root->right = buildTree(preorder,idx);
  return root; // return root itself
}

// function that traverse the tree on a certain manner
// Root->Left->Right
void preOrder(Node *root) {
  // Base Case:
  // if root hits a NULL value simpy return the control
  if (root == NULL) {
    return;
  }
  // print the root data
  cout << root->data << " ";
  // recursively call for the left subtree of a binary tree
  preOrder(root->left);
  // recursively call for the right subtree of a binary tree
  preOrder(root->right);
  return;
}

bool isIdentical(Node *p, Node *q) {
  if (p == NULL || q == NULL) {
    return p == q;
  }

  return p->data == q->data && isIdentical(p->left, q->left) &&
         isIdentical(p->right, q->right);
}

// function that check whether the given subtree is actually the subtree of the
// given main tree
bool isSubtree(Node *root, Node *subroot) {
  if (subroot == NULL) return true;  // An empty tree is always a subtree
  if (root == NULL || subroot == NULL) {
    return root == subroot;
  }

  if (root->data == subroot->data && isIdentical(root, subroot)) {
    return true;
  }

  return isSubtree(root->left, subroot) || isSubtree(root->right, subroot);
}

int main() {
  cout << "\n \t \t \t \t \t \t Program to  solve Subtree of Another Tree "
          "Problem..."
       << endl;
  cout << "\n \t \t \t \t \t "
          "\t======================================================"
       << endl;

  vector<int> preorder1 = {1, 2, -1, -1, 3, 4, -1, -1, 5, -1, -1};
  vector<int> preorder2 = {3, 4, -1, -1, 5, -1, -1};
  int idx1 = -1;
  Node *root = buildTree(preorder1,idx1);
  int idx2 = -1;
  Node *subroot = buildTree(preorder2,idx2);
  cout << "The PreOrder Traversal of the main tree is : ";
  cout << endl;
  preOrder(root);
  cout << endl;
  cout << "The PreOrder Traversal of the given subtree is : ";
  cout << endl;
  preOrder(subroot);
  cout << endl;
  bool isSub = isSubtree(root, subroot);
  if (isSub) {
    cout << "Given SubTree is the subtree of the main tree" << endl;
  } else {
    cout << "Given Subtree is not the subtree of the main tree" << endl;
  }
  cout << root->data << endl;
  cout << root->left->data << endl;
  cout << root->right->data << endl;
  return 0;
}