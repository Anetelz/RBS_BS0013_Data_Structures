#include "int_bst.hpp"
#include <algorithm>
#include <stdexcept>

// The postorder destructor is supplied and must not be removed.
IntBST::~IntBST() { destroy(root_); }
void IntBST::destroy(Node* node) noexcept {
    if (!node) return;
    destroy(node->left);
    destroy(node->right);
    delete node;
}

bool IntBST::contains(int key) const {
    Node* current = root_;

    while(current != nullptr){
        if(current->key == key){
            return true;
        } else if(current->key > key){ //Key is smaller than the current value 
            current = current->left; //Go left
        } else{//Key is larger than the current value
            current = current->right; //Go right    
        }
    }
    return false;
    
}

bool IntBST::insert(int key) { return insert_at(root_, key); }
bool IntBST::insert_at(Node*& node, int key) {
    
    if (node == nullptr) { //If the current location is empty
        node = new Node{key}; //Insert the key at this location
        size_++; 
        return true;
    }

    if (node->key == key) { //If the key already exists
        return false;
    } else if (node->key > key) { //If the current key is larger than the given key
        return insert_at(node->left, key);
    } else { //If the current key is smaller than the given key
        return insert_at(node->right, key);
    }

}

bool IntBST::erase(int key) { return erase_at(root_, key); }
bool IntBST::erase_at(Node*& node, int key) {
    
    //Searching the given key
    if(node == nullptr){ //If such a key does not exist
        return false;
    } else if(node->key > key){//If the current key is larger than the given one
        return erase_at(node->left, key);
    } else if(node-> key < key){ //If the current key is smaller than the given one
        return erase_at(node->right, key);
    }

    //The key is found
    //Check case 1: Leaf 
    if(node->left == nullptr && node->right == nullptr){
        //Clear parent/root link; delete node
        delete node; //Deletes this node
        node = nullptr; //Sets the parent pointer to this node as nullptr
    }

    //Check case 2: One child
    else if(node->right == nullptr){ //If the node only has a left child
        //Redirect parent/root link to surviving child; delete node.
        Node* temp = node;
        node = node->left;
        delete temp;

    }
    else if(node->left == nullptr){ //If the node only has a right child
        //Redirect parent/root link to surviving child; delete node.
        Node* temp = node;
        node = node->right;
        delete temp;
    }

    //Check case 3: Two children
    else{ 
        //Find **inorder successor** (smallest key in the right subtree),
        Node* successor = node->right;

        while (successor->left != nullptr) {
            successor = successor->left;
        }

        //copy that key to target
        node->key = successor->key;
        
        //delete the original successor node from the right subtree
        erase_at(node->right, successor->key);

        return true; //To prevent decrementing size_ twice.
    }

    size_--;
    return true;
}

std::vector<int> IntBST::inorder() const {
    std::vector<int> result;
    result.reserve(size_);
    inorder_at(root_, result);
    return result;
}
void IntBST::inorder_at(const Node* node, std::vector<int>& out) {
    //Inorder traversal uses left → node → right.

    if(node == nullptr){
        return;
    }

    inorder_at(node->left, out);
    out.push_back(node->key);
    inorder_at(node->right, out);  
}


int IntBST::height() const noexcept { return height_at(root_); }
int IntBST::height_at(const Node* node) noexcept {
    // TODO: recursively compute number of nodes on longest path.
    if(node == nullptr){ 
        return 0;
    }

    int left_height = height_at(node->left);
    int right_height = height_at(node->right);

    return std::max(left_height, right_height) + 1;
}

bool IntBST::check_invariant() const {
    std::size_t count = 0;
    return validate(root_, std::nullopt, std::nullopt, count) && count == size_;
}
bool IntBST::validate(const Node* node, std::optional<int> lower, std::optional<int> upper, std::size_t& count) {
    /*Must enforce **all ancestor bounds**:
    Left descendants inherit an upper bound = current key;
    Right descendants a lower bound = current key.
    The optional bounds avoid overflow problems for INT_MIN and INT_MAX.
    Count visited nodes and compare with size_. Merely checking immediate children is not sufficient.*/

    if(node == nullptr){
        return true;
    }

    if(node->left != nullptr && node->left->key >= node->key){
        return false; //The left node cannot contain a larger value
    }

    if(node->right != nullptr && node->right->key <= node->key){
        return false; //The right node cannot contain a smaller value
    }

    count++;
    
    if (!validate(node->left, lower, node->key, count)) {
        return false;
    }

    if (!validate(node->right, node->key, upper, count)) {
        return false;
    }

    return true;

}
