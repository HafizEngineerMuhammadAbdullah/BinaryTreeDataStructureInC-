#include <iostream>
#include <vector>
using namespace std;

class TreeNode {
public:
  int data;
  TreeNode *left;
  TreeNode *right;

  TreeNode(int data) {
    this->data = data;
    this->left = this->right = NULL;
  }
};

TreeNode *buildTree(vector<int> &preorder,int &idx) {
  idx++;

  if (idx >= preorder.size() || preorder[idx] == -1) {
    return NULL;
  }

  TreeNode *root = new TreeNode(preorder[idx]);
  root->left = buildTree(preorder, idx);
  root->right = buildTree(preorder, idx);
  return root;
}




void preOrder(TreeNode* root){
    if(root == NULL){
        return;
    }
    
    cout << root->data << " ";
    preOrder(root->left);
    preOrder(root->right);
}

void allPaths(TreeNode *root, string path, vector<string> &ans) {
  // Base case:
  // if the current node(root) is a leaf node means it has no children(both left
  // and right) then store the path into vector of string
  if (root->left == NULL && root->right == NULL) {
    ans.push_back(path);
    return;
  }

  // if left path exists then recursively call for the left subtree
  if (root->left) {
    allPaths(root->left, path + "->" + to_string(root->left->data), ans);
  }
  // if right path exists then recursively call for the right subtree
  if (root->right) {
    allPaths(root->right, path + "->" + to_string(root->right->data), ans);
  }
}
vector<string> binaryTreePaths(TreeNode *root) {
  vector<string> ans;
  if(root == NULL) return ans;
  string path = to_string(root->data);
  allPaths(root, path, ans);
  return ans;
}
int main() { 
    cout << "\n \t \t \t \t \t Program to find the paths of Binary Tree : ..." << endl;
    cout << "\n \t \t \t \t \t================================================" << endl;
    vector<int> preorder = {1,2,-1,-1,3,4,-1,-1,5,-1,-1};
    int idx = -1;
    TreeNode* root = buildTree(preorder,idx);
    preOrder(root);
    cout << endl;
    vector<string>ans = binaryTreePaths(root);
    for (auto val : ans)
    {
        cout << val << " ";
    }
    cout << endl;
 }