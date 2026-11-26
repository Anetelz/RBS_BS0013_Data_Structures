#include "int_avl.hpp"
#include <algorithm>
#include <cstdlib>

IntAVL::~IntAVL() { destroy(root_); }
void IntAVL::destroy(Node* p) noexcept {
    if (!p) return;
    destroy(p->left);
    destroy(p->right);
    delete p;
}
bool IntAVL::contains(int key) const noexcept {
    const Node* p = root_;
    while (p) {
        if (key == p->key) return true;
        p = key < p->key ? p->left : p->right;
    }
    return false;
}
void IntAVL::inorder_at(const Node* p, std::vector<int>& out) {
    if (!p) return;
    inorder_at(p->left, out);
    out.push_back(p->key);
    inorder_at(p->right, out);
}
std::vector<int> IntAVL::inorder() const {
    std::vector<int> result;
    result.reserve(size_);
    inorder_at(root_, result);
    return result;
}
bool IntAVL::insert(int key) { return insert_at(root_, key); }
void IntAVL::refresh(Node* p) noexcept {
    // TODO 1: cache the correct subtree height.
    //update cached subtree height using the node-count convention (empty 0, leaf 1).
    p->height = 1 + std::max(get_height(p->left), get_height(p->right)); 
}

void IntAVL::rotate_left(Node*& link) noexcept {
    // TODO 2: preserve the middle subtree, rewire and refresh heights.
    //preserve pivot's middle subtree, rewire both child links, refresh old root then pivot, replace owning link.
    Node* old_root = link; //The current root value
    Node* new_root = old_root->right; //The new root value 

    old_root->right = new_root->left; //preserve pivot's middle subtree
    new_root->left = old_root; //Make the new_root the new root by assigning the old_root as it's child

    // Refresh old root then pivot
    refresh(old_root);
    refresh(new_root);

    //Replace owning link
    link = new_root; //Node*& allows to directly modify it

}

void IntAVL::rotate_right(Node*& link) noexcept {
    // TODO 3: mirror the left rotation.
    //preserve pivot's middle subtree, rewire both child links, refresh old root then pivot, replace owning link.
    Node* old_root = link; //The current root value
    Node* new_root = old_root->left; //The new root value 
    old_root->left = new_root->right; //preserve pivot's middle subtree
    new_root->right= old_root; //Make the new_root the new root by assigning the old_root as it's child

    // Refresh old root then pivot
    refresh(old_root);
    refresh(new_root);

    //Replace owning link
    link = new_root; //Node*& allows to directly modify it
}
void IntAVL::rebalance(Node*& link) noexcept {
    // TODO 4: distinguish LL, RR, LR and RL using balance factors.
    //distinguish LL, RR, LR, RL; apply child pre-rotation in inside cases.

    //Calculate the balance factor for the root node. BF = h(left) - h(right)
    int BF = balance_factor(link); 

    //Checking L cases
    if(BF > 1){
        //If LR case - rotate left
        if(balance_factor(link->left) < 0){
            rotate_left(link->left);
        }
        //LL case - rotate right
        rotate_right(link);
    }

    //Checking R cases
    else if(BF < -1){

        //If RL case - rotate right
        if(balance_factor(link->right)>0){
            rotate_right(link->right);
        }

        //RR case - rotate left
        rotate_left(link);
    }
}


bool IntAVL::insert_at(Node*& link, int key) {
    if (!link) {
        link = new Node{key};
        ++size_;
        return true;
    }
    if (key == link->key) return false;
    const bool added = key < link->key ? insert_at(link->left, key)
                                       : insert_at(link->right, key);
    if (!added) return false;
    refresh(link);
    rebalance(link);
    return true;
}

bool IntAVL::validate(const Node* p, std::optional<int> lo,
                      std::optional<int> hi, std::size_t& count,
                      int& actual_height) noexcept {
    if (!p) { actual_height = 0; return true; }

    if ((lo && p->key <= *lo) || (hi && p->key >= *hi)) return false;

    ++count;

    int left_height = 0, right_height = 0;

    if (!validate(p->left, lo, p->key, count, left_height) ||
        !validate(p->right, p->key, hi, count, right_height)) return false;
        
    actual_height = 1 + std::max(left_height, right_height);
    // TODO 5: check stored height and local AVL balance bound.
    //finish the supplied recursive global BST/size traversal,
    //checking **actual** versus cached height and absolute balance factor no greater than one at every node.  

    //Checking the stored height
    if(p->height != actual_height){ //IF the stored height does not match the calculated real height
        return false;
    }

    //Checking the AVL balance bound
    if(std::abs(left_height - right_height) > 1){ 
        return false;
    }

    return true; 
}

bool IntAVL::check_invariant() const noexcept {
    std::size_t count = 0;
    int actual_height = 0;
    return validate(root_, std::nullopt, std::nullopt, count, actual_height)
        && count == size_ && actual_height == height();
}
