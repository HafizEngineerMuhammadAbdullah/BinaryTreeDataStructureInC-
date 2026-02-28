#include <iostream>
#include <queue>
#include <vector>
using namespace std;
// Definition for a binary tree node.
class TreeNode {
public:
  int data;
  TreeNode *left;
  TreeNode *right;

  TreeNode(int data) {
    this->data = data;
    this->left = this->right = nullptr;
  }
};

// Definition for a binary tree node with next pointer.
class Node {
public:
  int data;
  Node *left;
  Node *right;
  Node *next;

  Node(int data) {
    this->data = data;
    this->left = this->right = this->next = nullptr;
  }
};

// Function that insert a single in the BST
TreeNode *insert(TreeNode *root, int val) { // TC: O(n)
  if (root == nullptr) {
    return new TreeNode(val);
  }
  // if inputted value is equal to root node value then return the root node
  if (val == root->data) {
    return root;
  }
  if (val < root->data)
    root->left = insert(root->left, val);
  else {
    root->right = insert(root->right, val);
  }
  return root;
}

// function that build BST through the Array
TreeNode *buildBST(vector<int> &arr) { // TC: O(n * n)
  TreeNode *root = nullptr;
  for (auto val : arr) {
    root = insert(root, val);
  }
  return root;
}

// function that find IS=>left most node in right subtree
TreeNode *getInorderSuccessor(TreeNode *root) {
  while (root != nullptr && root->left != nullptr) {
    root = root->left;
  }
  return root;
}
// function that delete the node from the BST
// TC: O(n) in worst case when the BST is skewed and O(log n) in best case when
// the BST is balanced
TreeNode *deleteNode(TreeNode *root, int key) {
  // Base Case :
  // If the node which we wanna delete doesn't present in the BST,return from
  // the function
  if (root == nullptr) {
    return nullptr;
  }

  // firstly search that specific(particular) deleted Node in the BST
  // if the key  is smaller in value than root node value,try to search in the
  // left subtree of the root node
  if (root->data > key) {
    root->left = deleteNode(root->left, key);
  }
  // if the key  is greater in value than root node value,try to search in the
  // right subtree of the root node
  else if (root->data < key) {
    root->right = deleteNode(root->right, key);
  } else { // the node we wanna delete has found in the BST
    // when the deleted node has either one child (either left or right child)
    // node or no child(possibly a leaf) node
    if (root->left == nullptr) {
      TreeNode *temp = root->right;
      delete root;
      return temp;
    } else if (root->right == nullptr) {
      TreeNode *temp = root->left;
      delete root;
      return temp;
    } else { // when the node which we wanna delete has two children nodes
      // firstly,find the Inorder Successor of the root right child node
      // Inorder Successor=>left most node in the right subtree
      TreeNode *IS = getInorderSuccessor(root->right);
      root->data = IS->data; // overwrite the deleted node value with the
                             // Inorder Successor value
      root->right = deleteNode(
          root->right,
          IS->data); // delete the IS node to remove(prevent) duplicacy
    }
  }
  return root;
}

// fuction that connect the next right pointer of each node in the binary tree
// TC: O(n) where n is the number of nodes in the binary tree
// Sc: O(n) in worst case when the binary tree is skewed and O(log n) in best
// case when the binary tree is balanced
Node *connect(Node *root) {
  // Base Case:
  if (root == nullptr || root->left == nullptr) {
    return root;
  }
  // level order traversal using queue data structure
  queue<Node *> q;
  q.push(root);
  q.push(nullptr); // mark the end of the level by pushing nullptr in the queue
  // loop until the queue becomes empty
  while (q.size() > 0) {
    Node *curr = q.front();
    q.pop();
    // if the current node is nullptr, it means we have reached the end of a
    // level
    if (curr == nullptr) {
      // if the queue is not empty, it means there are more levels to process,
      // so we push another nullptr to mark the end of the next level
      if (!q.empty()) {
        q.push(nullptr);
        continue;
      } else { // if the queue is empty, it means we have processed all levels,
               // so we can break out of the loop
        break;
      }
    }

    // if the current node is not nullptr, we set its next pointer to the front
    // of the queue, which is the next node in the same level. If the front of
    // the queue is nullptr, it means there are no more nodes in the same level,
    // so we set the next pointer to nullptr.
    curr->next = q.front();

    // we then push the left and right children of the current node into the
    // queue
    if (curr->left) {
      q.push(curr->left);
    }

    if (curr->right) {
      q.push(curr->right);
    }
  }
  return root;
}

// Optimized Approach : TC: O(n) and SC: O(n) in worst case when the tree is
// skewed and O(log n) in best case when the tree is balanced
Node *connect(Node *root) {
  // Base Case:
  if (root == nullptr || root->left == nullptr) {
    return root;
  }
  // level order traversal using queue data structure
  queue<Node *> q;
  q.push(root);
  q.push(nullptr); // mark the end of the level by pushing nullptr in the queue
  // loop until the queue becomes empty
  Node *prev = nullptr;
  while (q.size() > 0) {
    Node *curr = q.front();
    q.pop();
    // if the current node is nullptr, it means we have reached the end of a
    // level
    if (curr == nullptr) {
      // if the queue is not empty, it means there are more levels to process,
      // so we push another nullptr to mark the end of the next level
      if (q.empty()) {
        break;
      }
      q.push(nullptr);
    } else {
      // we then push the left and right children of the current node into the
      // queue
      if (curr->left) {
        q.push(curr->left);
      }

      if (curr->right) {
        q.push(curr->right);
      }
      // if the current node is not nullptr, we set its next pointer to the
      // front
      // of the queue, which is the next node in the same level. If the front of
      // the queue is nullptr, it means there are no more nodes in the same
      // level, so we set the next pointer to nullptr.
      if (prev != nullptr)
        prev->next = curr;
    }
    prev = curr;
  }
  return root;
}
int main() {
  cout << "\n \t \t \t \t \t \t Program to Solve the Problem of Populate Next "
          "Right Pointer in Each Node "
       << ":... " << endl;
  cout << "\n \t \t \t \t \t "
       << "\t=====================================================" << endl;
}