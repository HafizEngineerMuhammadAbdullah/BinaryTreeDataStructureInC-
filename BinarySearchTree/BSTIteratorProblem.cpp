#include <iostream>
#include <stack>
#include <vector>
using namespace std;

struct TreeNode {
  int data;
  TreeNode *left;
  TreeNode *right;

  TreeNode(int data) : data(data), left(nullptr), right(nullptr) {}
};

// create class that track the iterator of Binary Search Tree(BST)
// SC : O(H)
class BSTIterator {
private:
  // create a stack of type TreeNode data structure
  stack<TreeNode *> s;
  // method that store the root left most node(pssibly left subtree) in the
  // stack
  void storeLeftNode(TreeNode *root) {
    while (root != nullptr) {
      s.push(root);
      root = root->left;
    }
  }

public:
  // constructor that store the root node & it's left subtree at the time of
  // initialization
  BSTIterator(TreeNode *root) { storeLeftNode(root); }

  // method that return the next element(node) data(value) of Binary Search
  // Tree(BST)
  // Average TC : O(1) (Amortized)
  // Although some calls involve a while loop, each node is pushed and popped exactly once across the whole traversal.
  int next() {
    // if stack is empty return -1
    if (s.empty()) {
      return -1;
    }
    TreeNode *ans = s.top();
    s.pop();

    storeLeftNode(ans->right);
    return ans->data;
  }

  // method that return true or false based on the condition that whether the
  // next element(node) exist in BST or not
  // TC : O(1)
  bool hasNext() { return s.size() > 0; }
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
  cout << "\n \t \t \t \t \t \t Program to Solve the Problem of BST Iterator "
          ":... "
       << endl;
  cout << "\n \t \t \t \t \t "
          "\t====================================================="
       << endl;

  vector<int> arr = {1, 5, 6, 9, 10, 145, 3};

  TreeNode *root = buildBST(arr);
  inorder(root);

  root = deleteNode(root, 6);
  cout << "\nAfter deletion: ";
  inorder(root);

  cout << endl;
  cout << "Inorder Traversal(Sorted Sequence)  of BST : ";
  inorder(root);
  cout << endl;

  BSTIterator bst(root);
  cout << bst.next() << endl;
  cout << bst.next() << endl;
  cout << bst.next() << endl;
  cout << bst.next() << endl;
  cout << bst.next() << endl;
  cout << bst.next() << endl;
  cout << bst.next() << endl;
  cout << bst.next() << endl;
  cout << boolalpha << bst.hasNext() << endl;
}