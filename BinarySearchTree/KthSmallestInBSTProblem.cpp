#include <climits>
#include <iostream>
#include <vector>
using namespace std;

// create a class call it TreeNode
class TreeNode {
public:
  int data;
  TreeNode *left;
  TreeNode *right;

  //    create a constructor for TreeNode class
  TreeNode(int data) {
    this->data = data;
    this->left = this->right = nullptr;
  }
};

// function that insert a single node inside the BST
TreeNode *insert(TreeNode *root, int val) {
  // Base Case :
  if (root == nullptr) {
    return new TreeNode(val);
  }
  // if inputted value is lesser than the root node value,push(add/insert) it to
  // the left subtree of the root node
  if (val < root->data) {
    root->left = insert(root->left, val);
  } else { // if inputted value is greater than the root node
           // value,push(add/insert) it to the right subtree of the root node
    root->right = insert(root->right, val);
  }
  return root; // return simply the root node from the current recursive level
}

// function that build the BST
TreeNode *buildBST(vector<int> &arr) {
  TreeNode *root = nullptr;
  for (auto val : arr) {
    root = insert(root, val);
  }
  return root;
}

TreeNode *getInorderSuccessor(TreeNode *root) {
  while (root != nullptr && root->left != nullptr) {
    root = root->left;
  }
  return root;
}
// function that remove(delete/eliminate/pop) the node from the BST
TreeNode *delNode(TreeNode *root, int key) {
  // Base Case:
  if (root == nullptr) {
    return nullptr;
  }

  // if key value is lesser than root node value,then search that particular
  // deleted node into the left subtree of the current root node
  if (key < root->data) {
    root->left = delNode(root->left, key);
  } else if (key >
             root->data) { // if key value is greater than root node value,then
                           // search that particular deleted node into the right
                           // subtree of the current root node
    root->right = delNode(root->right, key);
  } else { // deleted node has found
    // if the deleted node has either single node or no children nodes
    if (root->left == nullptr) {
      TreeNode *temp = root->right;
      delete root;
      return temp;
    } else if (root->right == nullptr) {
      TreeNode *temp = root->left;
      delete root;
      return temp;
    } else { // else if the deleted node has two child nodes
      TreeNode *IS = getInorderSuccessor(root->right);
      root->data = IS->data;
      root->right = delNode(root->right, IS->data);
    }
  }
  return root; // return simply the node from here
}

// Time: O(n)
// Space: O(h) (recursion stack)
static int prevOrder = 0;//take a variable that track the order of all of the nodes in  BST
int kthSmallest(TreeNode* root,int k){
    // Base Case :
    if(root == nullptr){
        return -1;
    }
    // For the Left Subtree
    if(root->left){
        int leftAns = kthSmallest(root->left,k);
        if(leftAns != -1){
            return leftAns;
        }
    }

    if(prevOrder + 1 == k){
        return root->data;
    }
    prevOrder = prevOrder + 1;//update the prevOrder for the next iteration
    // for the Right subtree
    if(root->right){
        int rightAns = kthSmallest(root->right,k);
        if(rightAns != -1){
            return rightAns;
        }
    }
    return -1;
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
  cout << "\n \t \t \t \t \t Program to find the Kth Smallest In Binary Search "
          "Tree(BST)"
       << endl;
  cout << "\n \t \t \t \t "
          "\t============================================================="
       << endl;
  vector<int> arr = {1, 2, 3, 4, 5, 6, 7, 8};
  TreeNode *root = buildBST(arr);
  inorder(root);
  cout << endl;
  cout << "Kth Smallest in BST is given by :" << kthSmallest(root,4) << endl;
  cout << endl;
}