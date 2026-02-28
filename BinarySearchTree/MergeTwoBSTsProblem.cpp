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

// Function to perform in-order traversal and store the elements in a vector
void inorder(TreeNode *root, vector<int> &arr) {
  // Base Case :
  if (root == nullptr)
    return;
  // Traverse the left subtree, visit the root node, and then traverse the right
  // subtree
  inorder(root->left,arr);
  arr.push_back(root->data);
  inorder(root->right,arr);
}

// TC:O(m+n) where m and n are the number of nodes in the two BSTs
// SC:O(m+n) for storing the in-order traversal of both BSTs and the merged array
TreeNode *mergeTwoBSTs(TreeNode *root1, TreeNode *root2) {
  if (!root1)
    return root2;
  if (!root2)
    return root1;
  vector<int> arr1;
  vector<int> arr2;

  // Merge the two BSTs by inserting all nodes of one BST into the other
  // We can use in-order traversal to get sorted order of elements and then
  // merge them
  // store the in-order traversal of both BSTs in separate vectors
  inorder(root1, arr1);
  inorder(root2, arr2);
  // vector to store the merged sorted elements from both BSTs
  vector<int> mergedArr;
  int i = 0;
  int j = 0;
  // Merge the two sorted arrays into a single sorted array
  while (i < arr1.size() && j < arr2.size()) {
    if (arr1[i] < arr2[j]) {
      mergedArr.push_back(arr1[i++]);
    } else {
      mergedArr.push_back(arr2[j++]);
    }
  }
  // If there are remaining elements in arr1, add them to mergedArr
  while (i < arr1.size()) {
    mergedArr.push_back(arr1[i++]);
  }
  // if there are remaining elements in arr2, add them to mergedArr
  while (j < arr2.size()) {
    mergedArr.push_back(arr2[j++]);
  }
  // function call to build a balanced BST from the merged sorted array and
  // return the root of the merged BST
  return buildBSTFromSortedArr(mergedArr, 0, mergedArr.size() - 1);
}

TreeNode *search(TreeNode *root, int key) {
  // Base Case : if the root is null or the root's data matches the key, return
  // the root
  if (!root || root->data == key)
    return root;
    // If the key is less than the root's data, search in the left subtree
  if (key < root->data)
    return search(root->left, key);
  return search(root->right, key);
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
  cout << "\n \t \t \t \t \t \t Program to Merge(Combine) Two Binary Search Trees(BSTs) :..."
       << endl;
  cout << "\n \t \t \t \t \t "
          "\t============================================================"
       << endl;

  vector<int> arr = {1, 5, 6, 9, 10, 145, 3};
  vector<int> arr1 = {2, 4, 7, 8, 11, 12, 13};
  vector<int> arr2 = {15, 16, 17, 18, 19, 20, 21};
  vector<int> seq; // vector to store the in-order traversal of the merged BST

  TreeNode *root = buildBST(arr);
  inorder(root);

  root = deleteNode(root, 6);
  cout << "\nAfter deletion: ";
  inorder(root);

  TreeNode* newRoot = mergeTwoBSTs(buildBST(arr1), buildBST(arr2));
  cout << "\nMerged BST Inorder Traversal: ";
  inorder(newRoot,seq);
  for(auto val : seq){
    cout << val << " ";
  }
}