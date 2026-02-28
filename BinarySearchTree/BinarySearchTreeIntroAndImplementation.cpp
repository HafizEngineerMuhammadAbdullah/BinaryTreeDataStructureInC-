#include <iostream>
#include <vector>
using namespace std;
// Create a Node class to create a an individual node for BST
struct Node {
  int data;
  Node *left;
  Node *right;

  // Create a parameterized constructor for Node class
  Node(int data) {
    this->data = data;
    this->left = this->right = nullptr;
  }
};

// function that insert(add/push) newNode inside BST
// TC:O(logn)
Node *insert(Node *root, int val) {
  // Base Case:
  if (root == nullptr) {
    return new Node(val);
  }
  // check if the value lesser than current node(root) value than
  // insert(add/push) it to it's left subtree
  if (val < root->data) {
    root->left = insert(root->left, val);
  } else { // check if the value greater than current node(root) value than
           // insert(add/push) it to it's right subtree
    root->right = insert(root->right, val);
  }
  return root; // return the current node (root) from the current recursive
               // level
}

// function that Build Binary Search Tree
Node *buildBST(vector<int> &arr) {
  // initialize root with a null value
  Node *root = nullptr;
  for (auto val : arr) {
    root = insert(root, val);
  }
  return root;
}

//to find the Inorder successor of the current node
Node *getInorderSuccessor(Node *root) {
  while (root != nullptr && root->left != nullptr) {
    root = root->left;
  }
  return root;
}

// TC:O(logn)
Node *delNode(Node *root, int key) {
  if (root == nullptr) {
    return nullptr;
  }

  //firstly search that particular node(deleted node) which you wanna delete 
  if (key < root->data) {
    root->left = delNode(root->left, key);
  } else if (key > root->data) {
    root->right = delNode(root->right, key);
  } else {//if the key has found 
    // Case 1 :When the (deleted node)root has either no children or single children
    if (root->left == nullptr) {
      Node *temp = root->right;
      delete root;
      return temp;
    } else if (root->right == nullptr) {
      Node *temp = root->left;
      delete root;
      return temp;
    } else { // Case 2 : When (current deleted) root(node) has two childrens
      // find the Inorder Successor firstly which is the left most node in the
      // right subtree
      Node *IS = getInorderSuccessor(root->right);
      root->data = IS->data;
      root->right =
          delNode(root->right, IS->data); // to prevent the duplicacy in our BST
    }
  }
  return root;
}

// TC:O(logn)
bool search(Node *root, int key) {
  // Base Case: if root has a null value return false from here because
  // eventually we have visited(traverse) all the BST nodes at last(finally) no node with the key value has found
  if (root == nullptr) {
    return false;
  }
  //if the key value has found in the BST tree return true from here
  if (root->data == key) {
    return true;
  }

  //if key doesn't found check on the left subtree 
  if (key < root->data) {
    return search(root->left, key);
  } else {//else if key doesn't found on the left subtree check on the right subtree
    return search(root->right, key);
  }
}

// TC:O(n)
void inorder(Node* root){
   if(root == nullptr) return;
  //  recursively call for the left subtree to traverse the left subtree of BST
   inorder(root->left);
  //  print the current node
   cout << root->data << " ";
   //  recursively call for the right subtree to traverse the right subtree of BST
   inorder(root->right);
}
int main() {
  cout << "\n \t \t \t \t \t \t Program to Implement Binary Search Tree(BST)"
       << endl;
  cout << "\n \t \t \t \t \t \t================================================"
       << endl;
  vector<int> arr = {3,2,1,4,5,6};
  Node* root = buildBST(arr);
  inorder(root);
  cout << endl;
  cout << boolalpha << search(root,0) << endl;
  cout << "Before Deleting : " << endl;
  inorder(root);
  cout << endl;
  delNode(root,1);
  cout << "After deleting : " << endl;
  inorder(root);
  
}