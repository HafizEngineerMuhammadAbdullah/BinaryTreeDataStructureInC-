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

TreeNode *search(TreeNode *root, int key) {
  if (!root || root->data == key)
    return root;
  if (key < root->data)
    return search(root->left, key);
  return search(root->right, key);
}
// function to find the IP
// Inorder Predecessor: The largest value smaller than the key.
TreeNode *getInorderPredecessor(TreeNode *root) {
  TreeNode *ans;
  while (root != nullptr) {
    ans = root;
    root = root->right;
  }
  return ans;
}
// function to find the IS
// Inorder Successor: The smallest value larger than the key.
TreeNode *getInorderSucc(TreeNode *root) {
  TreeNode *ans;
  while (root != nullptr) {
    ans = root;
    root = root->left;
  }
  return ans;
}
// function that find the Inorder Predecessor & Successor of any particular key
// TC:O(H),SC:O(1)
vector<int> getPredSucc(TreeNode *root, int key) {
  TreeNode *curr = root;
  TreeNode *pred = nullptr;
  TreeNode *succ = nullptr;

  // loop through BST until we reach at Null node
  while (curr != nullptr) {
    // if the key is lesser than current root node value,try to search in the
    // left subtree
    if (key < curr->data) {
      // assume that the curr node is the Inorder successor
      succ = curr;
      curr = curr->left;
    } else if (key >
               curr->data) { // else if the key is greater than current root
                             // node value,try to search in the right subtree
      // assume that the curr node is the Inorder Predecessor
      pred = curr;
      curr = curr->right;
    } else { // else the search key has been found
      if (curr->left) {
        // find the Inorder Predecessor of the curr root node
        // IP=>right most node  in the left subtree
        pred = getInorderPredecessor(curr->left);
      }

      if (curr->right) {
        // find the Inorder successor of the curr root node
        // IS=>left most node in the right subtree
        succ = getInorderSucc(curr->right);
      }
      break;
    }
  }
  // assume pred & succ always exist
  //   return {pred->data, succ->data};
  int p = (pred != nullptr) ? pred->data : -1;
  int s = (succ != nullptr) ? succ->data : -1;
  return {p,s};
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
  cout << "\n \t \t \t \t Find the Inorder Predecessor & Successor in the "
          "Binary Search Tree(BST) of a particular(specific) key: ..."
       << endl;
  cout << "\n \t \t \t \t="
          "===================================================================="
          "========================="
       << endl;

  vector<int> preorder = {6, 3, 1, 4, 8, 9};
  vector<int> arr = {1, 2, 4, 6, 3, 1};
  TreeNode *root = buildBST(arr);
  inorder(root);
  root = deleteNode(root, 6);
  cout << "\nAfter deletion: ";
  inorder(root);
  cout << endl;

  int key = 2;
  vector<int> ans = getPredSucc(root, key);
  cout << "Predecessor  : " << ans[0] << endl;
  cout << "Successor  : " << ans[1] << endl;
}