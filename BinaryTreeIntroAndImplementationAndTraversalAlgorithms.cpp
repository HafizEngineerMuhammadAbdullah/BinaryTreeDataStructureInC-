#include <iostream>
#include <queue>
#include <vector>
using namespace std;
// create a class called Node for Binary Tree
class Node {
public:
  int data;
  Node *left;
  Node *right;

  // constructor of the Node class
  Node(int data) {
    this->data = data;
    this->left = this->right = NULL;
  }
};

// buildTree function to build a binary tree from the given preOrder vector
static int idx = -1;
Node *buildTree(vector<int> preorder) {
  idx++;

  if (preorder[idx] == -1) {
    return NULL;
  }
  // create a new Node called it root
  Node *root = new Node(preorder[idx]);

  // call recursively for the left subtree
  root->left = buildTree(preorder);
  // call recursively for the right subtree
  root->right = buildTree(preorder);
  // return the current node address of the tree
  return root;
}

// PreOrder Traverse Algorithm means to visit or to travel each of the nodes of
// a tree in a certain manner(or logic) Root->Left->Right
void preOrder(Node *root) {
  // Base case:
  if (root == NULL) {
    return; // return the control
  }

  // print the root value firstly as it is preOrder traversal algorithm.
  cout << root->data << " ";
  // call recursively for the left subtree of the current root(node)
  preOrder(root->left);
  // call recursively for the right subtree of the current root(node)
  preOrder(root->right);
}

// InOrder Traverse Algorithm means to visit or to travel each of the nodes of a
// tree in a certain manner(or logic) Left->Root->Right
void inOrder(Node *root) {
  // Base case:
  if (root == NULL) {
    return; // return the control
  }

  // call recursively for the left subtree of the current root(node)
  inOrder(root->left);
  // print the root value after the left subtree of the current root (Node) has
  // been traversed
  cout << root->data << " ";
  // call recursively for the right subtree of the current root(node)
  inOrder(root->right);
}

// PostOrder Traverse Algorithm means to visit or to travel each of the nodes of
// a tree in a certain manner(or logic) Left->Right->Root
void postOrder(Node *root) {
  // Base case:
  if (root == NULL) {
    return; // return the contro from here
  }

  // call recursively for the left subtree of the current root(node)
  postOrder(root->left);
  // call recursively for the right subtree of the current root(node)
  postOrder(root->right);
  // print the data or a value of the current root (node) of a Binary tree after
  // the left and right subtree of the current root (Node) has been traversed
  cout << root->data << " ";
}

// LevelOrder Traverse Algorithm means to visit or to travel each of the nodes
// of a tree in a certain manner(or logic) level by level from left to right
void levelOrder(Node *root) {
  // create a queue and store an address of each node of BT
  queue<Node *> q;
  q.push(root);
  q.push(NULL);

  // run the loop until the queue becomes empty
  while (q.size() > 0) {
    Node *curr = q.front();
    q.pop();

    // add a logic for new line
    // when we encounter NULL, we need to go to the next line
    if (curr == NULL) {
      // when queue becomes empty
      if (!q.empty()) {
        cout << endl;
        q.push(NULL);
        continue;
      } else { // when queue becomes empty
        break;
      }
    }

    // print the data of the current node
    cout << curr->data << " ";
    // push the left child of the current node into the queue
    if (curr->left != NULL) {
      q.push(curr->left);
    }

    // push the right child of the current node into the queue
    if (curr->right != NULL) {
      q.push(curr->right);
    }
  }
}
int main() {
  cout << "\n \t \t \t \t \t \t Binary Tree Implementation and Traversal "
          "Algorithms in C++"
       << endl;
  cout << "\n \t \t \t \t \t "
          "\t---------------------------------------------------------------"
       << endl;

  vector<int> preorder = {1, 2, -1, -1, 3, 4, -1, -1, 5, -1, -1};
  Node *root = buildTree(preorder);
  cout << "\n \t \t \t \t \t \t PreOrder Traversal of the Binary Tree: ";
  cout << "\n \t \t \t \t \t \t-------------------------------------------"
       << endl;
  cout << " \n The PreOrder Traversal of the Binary Tree is as follows: "
       << endl;
  cout << " \n ";
  preOrder(root);
  cout << "\n \t \t \t \t \t \t InOrder Traversal of the Binary Tree: ";
  cout << "\n \t \t \t \t \t \t-------------------------------------------"
       << endl;
  cout << " \n The InOrder Traversal of the Binary Tree is as follows: ";
  cout << " \n ";
  inOrder(root);
  cout << "\n \t \t \t \t \t \t PostOrder Traversal of the Binary Tree: ";
  cout << "\n \t \t \t \t \t \t---------------------------------------------"
       << endl;
  cout << " \n The PostOrder Traversal of the Binary Tree is as follows: "
       << endl;
  cout << " \n ";
  postOrder(root);
  cout << "\n \t \t \t \t \t \t LevelOrder Traversal of the Binary Tree: ";
  cout << "\n \t \t \t \t \t \t---------------------------------------------"
       << endl;
  cout << " \n The LevelOrder Traversal of the Binary Tree is as follows: "
       << endl;
  cout << " \n ";
  cout << endl;
  levelOrder(root);
  return 0;
}