#include <climits>
#include <iostream>
#include <vector>
using namespace std;

struct TreeNode {
  int data;
  TreeNode *left;
  TreeNode *right;

  TreeNode(int data) : data(data), left(nullptr), right(nullptr) {}
};

// Function that insert single node in BST
TreeNode *insert(TreeNode *root, int val) {
  // Base Case :
  if (root == nullptr) {
    return new TreeNode(val);
  }
  // if inputted value is lesser than root  node value then insert(put/push/add)
  // it to the left subtree of the root node so that it fullfills the BST
  // requirements
  if (val < root->data) {
    root->left = insert(root->left, val);
  }
  // if inputted value is greater than root node value then insert(put/push/add)
  // it to the leftright subtree of the root node so that it fullfills the BST
  // requirements
  else {
    root->right = insert(root->right, val);
  }
  return root;
}
// Function that build BST
TreeNode *buildBST(vector<int> &arr) {
  TreeNode *root = nullptr;
  for (auto val : arr) {
    root = insert(root, val);
  }
  return root;
}

// Function that find IS=>left most node in right subtree
TreeNode *getInorderSuccessor(TreeNode *root) {
  while (root != nullptr && root->left != nullptr) {
    root = root->left;
  }
  return root;
}

// Function that delete the node from the BST
TreeNode *deleteNode(TreeNode *root, int key) {
  // Base Case :
  if (root == nullptr) {
    return nullptr;
  }
  // firsly try  to search(find) that particular key node in BST for
  // delete(pop/remove/eliminate) that specific node
  // if key value is lesser than root node value ,try to search(find) it to  the
  // left subtree of the root node
  if (key < root->data) {
    root->left = deleteNode(root->left, key);
  } else if (key > root->data) { // if key value is greater than root node value
                                 // ,try to search(find) it to  the right
                                 // subtree of the root node
    root->right = deleteNode(root->right, key);
  } else { // that particular(specific) deleted node has been found(searched)
    // Case I : When the deleted node has either no children node or only has
    // one child node either in Left subtree(side) or in right subtree(side)
    if (root->left == nullptr) {
      TreeNode *temp = root->right;
      delete root;
      return temp;
    } else if (root->right == nullptr) {
      TreeNode *temp = root->left;
      delete root;
      return temp;
    } else { // that apesific node has two child nodes
      // firstly find the Inorder Successor which is the left most  node in
      // the right subtree
      TreeNode *IS = getInorderSuccessor(root->right);
      root->data = IS->data; // overwrite the old root node value
      root->right = deleteNode(
          root->right,
          IS->data); // delete the IS of that root node to prevent the duplicacy
    }
  }
  return root; // return the root simply from here
}

// Time Complexity: O(n)
// Space Complexity: O(h)
TreeNode *buildBSTFromPreorder(vector<int> &preorder, int &i, int bound) {
  // Base Case :
  if (i >= preorder.size() || preorder[i] > bound) {
    return nullptr;
  }
  TreeNode *root = new TreeNode(preorder[i++]);
  // Build left Subtree
  root->left = buildBSTFromPreorder(preorder, i, root->data);
  // Build Right Subtree
  root->right = buildBSTFromPreorder(preorder, i, bound);
  return root;//return root from the current recursive level
}

TreeNode *search(TreeNode *root, int key) {
  if (!root || root->data == key)
    return root;
  if (key < root->data)
    return search(root->left, key);
  return search(root->right, key);
}

void inorder(TreeNode *root) {
  // Base Case :
  if (root == nullptr)
    return;
  inorder(root->left);
  cout << root->data << " ";
  inorder(root->right);
}
int main() {
  cout << "\n \t \t \t \t Program to Construct or to Build Binary Search "
          "Tree(BST) From(Using) PreOrder Sequence : ..."
       << endl;
  cout << "\n \t \t \t \t="
          "============================================================================================="
       << endl;

  vector<int> preorder = {6, 3, 1, 4, 8, 9};
  vector<int> arr = {1, 2, 3, 4, 6, 3, 1};
  TreeNode *root = buildBST(arr);
  inorder(root);
  root = deleteNode(root, 6);
  cout << "\nAfter deletion: ";
  inorder(root);
  cout << endl;
  // ... after first deletion
  cout << "\nPreorder Construction: ";
  int i = 0;
  TreeNode *newRoot = buildBSTFromPreorder(preorder, i, INT_MAX);
  inorder(newRoot);
}