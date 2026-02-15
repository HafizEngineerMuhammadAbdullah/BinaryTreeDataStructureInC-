#include <iostream>
#include <vector>
using namespace std;

class TreeNode {
public:
  int data;
  TreeNode *left;
  TreeNode *right;

  TreeNode(int data) {
    this->data = data;
    this->left = nullptr;
    this->right = nullptr;
  }
};

int search(vector<int> &inorder, int st, int end, int val) {
  for (size_t i = st; i <= end; i++) {
    if (inorder[i] == val) {
      return i;
    }
  }
  return -1;
}

TreeNode *buildTree(vector<int> &preorder, vector<int> &inorder, int &preIdx,
                    int left, int right) {
  // Base case:
  // if left becomes greater than right return nullptr
  if (left > right) {
    return nullptr;
  }

  // create a newNode of current preorder with preIdx value
  TreeNode *root = new TreeNode(preorder[preIdx]);
  int inIdx = search(inorder, left, right, preorder[preIdx]);
  preIdx++; // increment the preIdx to traverse the preorder sequence
  // recursively call to build Tree for the left subtree
  root->left = buildTree(preorder, inorder, preIdx, left, inIdx - 1);
  // recursively call to build Tree for the right subtree
  root->right = buildTree(preorder, inorder, preIdx, inIdx + 1, right);
  // return the root of the Tree from the current recursive level
  return root;
}

void inOrder(TreeNode *root) {
  if (root == nullptr) {
    return;
  }

  inOrder(root->left);
  cout << root->data << " ";
  inOrder(root->right);
}
int main() {

  vector<int> preorder = {3, 9, 20, 15, 7};
  vector<int> inorder = {9, 3, 15, 20, 7};
  int preIdx = 0;
  TreeNode *root = buildTree(preorder, inorder, preIdx, 0, preorder.size() - 1);
  inOrder(root);

  return 0;
}