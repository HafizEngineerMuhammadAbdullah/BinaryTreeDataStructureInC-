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

// function to build a balanced BST from a sorted array
TreeNode *buildBSTFromSortedArr(const vector<int> &arr, int start, int end) {
  // Base case: if the start index is greater than the end index, return nullptr
  if (start > end) {
    return nullptr;
  }
  // Find the middle element to maintain balance
  int mid = start + (end - start) / 2;
  // Create a new node with the middle element and recursively build left and
  // right subtrees
  TreeNode *node = new TreeNode(arr[mid]);
  node->left = buildBSTFromSortedArr(arr, start, mid - 1);
  node->right = buildBSTFromSortedArr(arr, mid + 1, end);
  return node;
}
// Time Comlexity : O(n)=>since we traverse the whole BST nodes
// Space Complexity : O(1)=>because of no call stack we used here
// function to recover(restore) BST to transform BST into original BST
void recoverBST(TreeNode *root) {
  // declare three pointers to keep track of the first and second nodes that are
  // out of order and the previous node during the traversal
  TreeNode *first = nullptr;
  TreeNode *second = nullptr;
  TreeNode *prev = nullptr;
  // loop(walk) through BST nodes
  while (root != nullptr) {
    // firstly,check that whether the current root left child node is a NULL
    // node or not,if so there is no need to move further onto the  left subtree
    // so visit the root node and perform the desired work at root level
    if (root->left == nullptr) {
      if (prev != nullptr && prev->data > root->data) {
        if (!first) {
          first = prev;
        }
        second = root;
      }
      prev = root;        // update the prev node to the current root node
      root = root->right; // move the root node to it's right child
    } else {
      // else root left child node is not a NULL node,then find the Inorder
      // Predecessor of the current root node firstly
      // Inorder Predecessor=>right most node in the left subtree
      TreeNode *IP =
          root->left; // initialize the IP with the curr root left child node
      // update the IP till it found
      while (IP->right != nullptr && IP->right != root) {
        IP = IP->right;
      }

      // Case I : Inorder Predecessor right child node is pointing towards the
      // 'NULL' node that means the temporary connection(thread) between IP and
      // curr root node hasn't yet been created,so create firstly
      // thread(temporary connection) between IP and curr root node so there is
      // exist a direct path(way) to backtrack(move back to curr root node)
      // after visiting(traversing) all of the left subtree nodes of the curr
      // root node Thread Not created yet
      if (IP->right == nullptr) {
        IP->right =
            root; // establish a connection between IP & current root node
        root = root->left; // move the root node to it's left subtree
      } else {
        // Case II : Thread Already exists
        // means we have to destroy(remove) the temporary thread(connection)
        // which we have established earlier between IP and current root
        // node,since there is no need of it
        if (prev != nullptr && prev->data > root->data) {
          if (!first) {
            first = prev;
          }
          second = root;
        }
        prev = root;         // update the prev node to the current root node
        IP->right = nullptr; // point the IP to 'NULL' node
        root = root->right;  // move the root node to it's right child
      }
    }
  }
  if (first && second) {
    int temp = first->data;
    first->data = second->data;
    second->data = temp;
  }
}

// Function to perform in-order traversal and print the elements of the BST
void inorder(TreeNode *root) {
  // Base Case :
  if (root == nullptr)
    return;
  // Traverse the left subtree, visit the root node, and then traverse the right
  // subtree
  inorder(root->left);
  cout << (root->data) << " ";
  inorder(root->right);
}
int main() {
  cout << "\n \t \t \t \t Program to Recover A Binary Search Tree(BST) "
          "Using Iteration(Morris Inorder Traversal) "
          ":..."
       << endl;
  cout << "\n \t \t \t \t==========================="
          "=================================================================="
       << endl;

  vector<int> arr = {1, 5, 6, 9, 10, 145, 3};

  TreeNode *root = buildBST(arr);
  inorder(root);

  root = deleteNode(root, 6);
  cout << "\nAfter deletion: ";
  inorder(root);

  // Manually break the BST to test recovery
  // Let's say we swap the root's data with one of its children
  TreeNode *node1 = root; // Just as an example
  TreeNode *node2 = root->right;
  int temp = node1->data;
  node1->data = node2->data;
  node2->data = temp;

  cout << "\nBroken Tree: ";
  inorder(root);

  recoverBST(root);

  cout << "\nRecovered Tree: ";
  inorder(root);
}