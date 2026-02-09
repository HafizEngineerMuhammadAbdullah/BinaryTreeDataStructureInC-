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

Node *buildTree(vector<int> preorder,int &idx) {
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

// function that return true or false on the basis of checking whether the given
// the two trees are same (similar/identical) or not
bool isIdentical(Node *p, Node *q) {
  // Base Case:
  if (p == NULL && q == NULL) {
    return true;
  } else if(p == NULL || q == NULL){
    return false;
  }
  // if current root value is same
  if (p->data == q->data) {
    // recursively call for the left subtrees to check whether the left subtrees
    // of both of the trees  are identical or not
    bool isLeftSame = isIdentical(p->left, q->left);
    // recursively call for the right subtrees to check whether the right
    // subtrees of both of the trees are identical or not
    bool isRightSame = isIdentical(p->right, q->right);
    return isLeftSame && isRightSame;
  } else {
    return false;
  }
}

bool isSameTree(Node* p,Node* q){
    if(p == NULL || q == NULL){
        return p == q;
    }

    // recursively call for the left subtrees to check whether the left subtrees
    // of both of the trees  are identical or not
    bool isLeftSame = isSameTree(p->left,q->left);
    // recursively call for the right subtrees to check whether the right
    // subtrees of both of the trees are identical or not
    bool isRightSame = isSameTree(p->right,q->right);
    return isLeftSame && isRightSame && p->data == q->data;
}

int main() {
  cout << "\n \t \t \t \t \t \t Program to  solve Identical Or Same Tree "
          "Problem..."
       << endl;
  cout << "\n \t \t \t \t \t "
          "\t======================================================"
       << endl;
  cout << boolalpha; // to print boolean values as true or false
  vector<int> preorder1 = {1, 2, -1, -1, 3, 4, -1, -1, 5, -1, -1};
  vector<int> preorder2 = {1, 2, -1, -1, 3, 4, -1, -1, 5, -1, -1};
  int idx1 = -1;
  Node *root1 = buildTree(preorder1,idx1);
  int idx2 = -1;
  Node *root2 = buildTree(preorder2,idx2);
  cout << "The PreOrder Traversal of the given first tree is : ";
  cout << endl;
  preOrder(root1);
  cout << endl;
  cout << "The PreOrder Traversal of the given second tree is : ";
  cout << endl;
  preOrder(root2);
  cout << endl;
  cout << "Is the given two trees are identical : " << isIdentical(root1, root2) << endl;
  cout << "Is the given two trees are same : " << isSameTree(root1, root2) << endl;
  cout << root1->data << endl;
  cout << root1->left->data << endl;
  cout << root1->right->data << endl;
  return 0;
}