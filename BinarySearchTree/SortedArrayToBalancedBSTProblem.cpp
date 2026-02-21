#include <iostream>
#include <vector>
using namespace std;

// Create  a Node class to Create an individual Nodes for BST
class TreeNode{
  public:
  int data;
  TreeNode* left;
  TreeNode* right;

// Create a parameterized constructor for Node class
  TreeNode(int data){
    this->data = data;
    this->left = this->right= nullptr;
  }
};


//function that push(add/insert) single node into BST by following the properties of BST
TreeNode* insert(TreeNode* root,int val){
    // Base Case :
   if(root == nullptr){
    return new TreeNode(val);
    // return newNode(val);
   }
   
// if the inputted value is lesser than root node value add it to the left subtree of the current root node
   if(val < root->data){
    root->left = insert(root->left,val);
   } else{// else if the inputted value is greater than the root node value add it to the right subtree of the current root node
    root->right = insert(root->right,val);
   }
   return root;//return the current root node from the current recursive level

}

// function that build BST
TreeNode* buildBST(vector<int> &arr){
     TreeNode* root = nullptr;
     for(auto val : arr){
       root =  insert(root,val);
     }
     return root;
}

// function that return the IS(Inorder Successor) of the BST which is the left most node in the right subtree
TreeNode* getInorderSuccessor(TreeNode* root){
    while(root!= nullptr && root->left != nullptr){
        root = root->left;
    }
    return root;
}

// function that delete the node from the BST and rearrange a new connection
TreeNode* delNode(TreeNode* root,int key){
    // Base Case:
    if(root == nullptr){
        return nullptr;
    }
    // if key value is lesser than root node value,search it to the left subtree of the current root node
    if(key < root->data){
        root->left = delNode(root->left,key);
    } else if(key > root->data){// if key value is greater than root node value,search it to the right subtree of the current root node
        root->right = delNode(root->right,key);
    } else{//Case I : if the root has either no child or single child
        if(root->left == nullptr){
            TreeNode* temp = root->right;
            delete root;
            return temp;
        } else if(root->right == nullptr){
            TreeNode* temp = root->left;
            delete root;
            return temp;
        } else{//Case II : if the root has two childrens
            // find the Inorder Successor node for the current root node of BST
            TreeNode* IS = getInorderSuccessor(root->right);
            root->data = IS->data;//overwrite the root value with IS value
            root->right = delNode(root->right,IS->data);//delete the duplicate node to prevent the duplicacy
        }
    }
    return root;//return simply the root from here
}
// Time Complexity: O(n)
// Space Complexity: O(log n) (recursion stack)
// Function that Transform the Sorted Array into Balanced BST
TreeNode* sortedArrayToBalancedBST(vector<int> &nums,int st,int end){
    if(st > end){
        return nullptr;
    }

    // determine(calculate) for the mid node
    int mid = st + (end - st) / 2;
    // create a root node with the help of mid node
    TreeNode* root =  new TreeNode(nums[mid]);
    // recursively call for the left subtree to create node for the left subtree
    root->left = sortedArrayToBalancedBST(nums,st,mid - 1);
    // recursively call for the right subtree to create node for the right subtree
    root->right = sortedArrayToBalancedBST(nums,mid + 1,end);
    // return simply the root node from here. 
    return root;
}

void inorder(TreeNode* root){
    if(root == nullptr){
        return;
    }
    inorder(root->left);
    cout << root->data << " " ;
    inorder(root->right);
}
int main(){
     cout << "\n \t \t \t \t \t \t Program to Convert the Sorted Array to Balanced BST" << endl;
     cout << "\n \t \t \t \t \t \t=======================================================" << endl;
     vector<int> arr = {-10,-5,-3,-2,0,1,3,5,7};
     TreeNode* root = buildBST(arr);
     TreeNode* node = sortedArrayToBalancedBST(arr,0,arr.size() - 1);
     inorder(root);
     cout << endl;
     inorder(node);


}