#include <iostream>
#include <queue>
#include <utility>
#include <vector>
using namespace std;

// create a TreeNode class
// ------------------- TreeNode Class -------------------
class TreeNode {
public:
  int data;
  TreeNode *left;
  TreeNode *right;
  // create a parameterized constructor for tree node class
  TreeNode(int data) {
    this->data = data;
    this->left = this->right = NULL;
  }
};
// build a binary tree for node class
// This function builds a binary tree using preorder traversal vector
// -1 represents NULL node
TreeNode *buildTree(vector<int> &preorder, int &idx) {
  idx++;

  // Base case: if index exceeds size or value is -1, return NULL
  if (idx >= preorder.size() || preorder[idx] == -1) {
    return NULL;
  }
  // Create current node
  TreeNode *root = new TreeNode(preorder[idx]);
  // Recursively build left subtree
  root->left = buildTree(preorder, idx);
  // Recursively build right subtree
  root->right = buildTree(preorder, idx);
  return root; // return root of current subtree
}

// ------------------- Level Order Traversal -------------------
// Prints tree level by level (BFS traversal)
void levelOrderTraversal(TreeNode *root) {
  if (root == NULL)
    return;
  queue<TreeNode *> q; // queue to store nodes
  q.push(root);
  q.push(NULL); // marker for new level

  while (!q.empty()) {
    TreeNode *curr = q.front();
    q.pop();
    // If NULL encountered, it means end of one level
    if (curr == NULL) {
      if (!q.empty()) {
        cout << endl; // move to next line for next level
        q.push(NULL); // add level marker again
        continue;
      } else {
        break; // traversal finished
      }
    }

    // Print current node data
    cout << curr->data << " ";
    // Push left child if exists
    if (curr->left) {
      q.push(curr->left);
    }
    // Push right child if exists
    if (curr->right) {
      q.push(curr->right);
    }
  }
}
// Time: O(n)
// Space: O(n)

// ------------------- Maximum Width of Binary Tree -------------------
// This function calculates the maximum width of a binary tree
int maxWidth(TreeNode *root) {
  if (!root)
    return 0;
  // create a queue that store an address of node and an int idx value
  // Queue stores pair of (TreeNode pointer, index)
  queue<pair<TreeNode *, unsigned long long>> q;
  
  // Push root with index 0
  q.push({root, 0});
  int maxWidth = 0;
  while (q.size() > 0) {
    int currLevelSize = q.size();
    unsigned long long stIdx = q.front().second;
    unsigned long long endIdx = q.back().second;
    // update the maxWidth
    
    // Calculate width of current level
    maxWidth = max(maxWidth, (int)(endIdx - stIdx + 1));
       // Traverse current level
    for (size_t i = 0; i < currLevelSize; i++) {
      auto curr = q.front();
      q.pop();
        // Assign index to left child
      if (curr.first->left) {
        q.push({curr.first->left, curr.second * 2 + 1});
      }
       // Assign index to right child
      if (curr.first->right) {
        q.push({curr.first->right, curr.second * 2 + 2});
      }
    }
  }
  return maxWidth;// return maximum width
}


// ------------------- Preorder Traversal -------------------
// Prints tree in preorder: Root → Left → Right
void preOrder(TreeNode *root) {
  if (root == NULL)
    return;
  cout << root->data << " ";
  preOrder(root->left);
  preOrder(root->right);
}

int main() {
  cout << "\n \t \t \t \t \t Program to Find the Maximum Width of A Binary Tree"
       << endl;
  cout << "\n \t \t \t \t \t==================================================="
       << endl;
         // Preorder representation of tree (-1 means NULL)
  vector<int> preorder = {1, 2, 4, -1, -1, 5, -1, -1, 3, 4, -1, -1, 6, -1, -1};
  int idx = -1;
    // Build binary tree
  TreeNode *root = buildTree(preorder, idx);
   // Print tree level-wise
  cout << "Level Order Traversal is : " << endl;
  levelOrderTraversal(root);
  cout << endl;
    // Print tree preorder
  cout << "Preorder Order Traversal is : " << endl;
  preOrder(root);
  cout << endl;
    // Print maximum width
  cout << "Maximum width  of Binary Tree is given by " << maxWidth(root)
       << endl;
}