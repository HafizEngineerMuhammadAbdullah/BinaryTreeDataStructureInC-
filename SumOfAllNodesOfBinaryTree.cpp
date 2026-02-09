#include <climits>
#include <vector>
#include <iostream>
using namespace std;
// create a class called Node for Binary Tree
class Node {
public:
  int data;
  Node *left;
  Node *right;

  // create a constructor for Node class
  Node(int data) {
    this->data = data;
     this->left = this->right = NULL; }
};


//method to build a binary tree from the given preOrder vector
static int idx = -1;
Node* buildTree(vector<int> &preOrder){
    idx++;//update the idx to traverse the preOrder vector

    //base case
    if(preOrder[idx] == -1){
        return NULL;
    }


    //create a newNode called it root
    Node* root = new Node(preOrder[idx]);
    //recursively call for the left subtree of a binary tree to build the left subtree
    root->left = buildTree(preOrder);
    //recursively call for right subtree of a binary tree to build the right subtree
    root->right = buildTree(preOrder);
    //return the current node address of the tree
    return root;
}


int sumOfNodes(Node *root) {
  // Base Case:
  // if root(current node) has a value 'NULL' return 0
  if (root == NULL) {
    return 0;
  }

  // recursively call for the left subtree of a binary tree to calculate the
  // sum of Nodes for the left subtree
  int leftSum = sumOfNodes(root->left);
  // recursively call for the right subtree of a binary tree to calculate the
  // sum of nodes for the right subtree
  int rightSum = sumOfNodes(root->right);
  // calculate the total sum Nodes of the current root(node) of a binary tree and return it
  return leftSum + rightSum + root->data;
}

int main() {
  
  cout << "\n \t \t \t \t \t \t Program to find the sum of all nodes of a Binary Tree" << endl;
  cout << "\n \t \t \t \t \t \t=============================================================" << endl;
  vector<int> preOrder = {1, 2, 4, -1, -1, 5, -1, -1, 3, -1, 6, -1, -1};
  Node* root = buildTree(preOrder);
  int sum = sumOfNodes(root);
  cout << "\n \t \t \t \t \t \tThe sum of all nodes of the Binary Tree is: " << sum << endl;
  cout << "\n \t \t \t \t \t \t=================================================" << endl;

     return 0; 
  }