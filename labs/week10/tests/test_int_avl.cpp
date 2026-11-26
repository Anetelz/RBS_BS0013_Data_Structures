#include "int_avl.hpp"
#include <cassert>
#include <climits>
#include <iostream>
#include <set>
#include <vector>

void check_case(std::vector<int> keys, std::vector<int> expected) {
    IntAVL tree;
    for (int key : keys) {
        assert(tree.insert(key));
        assert(tree.check_invariant());
    }
    assert(tree.inorder() == expected);
    assert(tree.size() == expected.size());
    assert(tree.height() <= 2);
    for (int key : expected) assert(tree.contains(key));
    assert(!tree.contains(999));
}

//Add **two additional meaningful tests**,
//including one longer insertion sequence with nonempty middle subtrees.
void test_longer_insertion_seq(){
    IntAVL tree;
    
    //Inserting keys and making sure that the balanced search tree invariants have no problems
    std::vector<int> keys = {1, 3, 4, 454, 365, 433, 23, 24, 12, 33, 22, 34, 2, 444, 32, 222, 15, 62, 47, 59, 101};
    for(int key : keys){
        assert(tree.insert(key));
        assert(tree.check_invariant());
    }

    //Checking that all of the inserted keys are present
    std::vector<int> sorted = {1, 2, 3, 4, 12, 15, 22, 23, 24, 32, 33, 34, 47, 59, 62, 101, 222, 365, 433, 444, 454};
    assert(tree.inorder() == sorted);
    assert(tree.size() == keys.size());
}

void test_double(){
    IntAVL tree;
    
    //Inserting keys and making sure that the balanced search tree invariants have no problems
    std::vector<int> keys = {1, 2, 3, 4, 5, 6, 7, 8, 9, 100};
    for(int key : keys){
        assert(tree.insert(key));
        assert(tree.check_invariant());
    }

    assert(!tree.insert(100));
    assert(!tree.insert(4));
    assert(tree.insert(101));

    //Checking that all of the inserted keys are present
    std::vector<int> sorted = {1, 2, 3, 4, 5, 6, 7, 8, 9, 100, 101};
    assert(tree.inorder() == sorted);
    assert(tree.size() == keys.size() + 1);
}



int main() {
    IntAVL empty;
    assert(empty.check_invariant() && empty.height() == 0);
    assert(!empty.contains(10));
    check_case({30,20,10}, {10,20,30}); // LL
    check_case({10,20,30}, {10,20,30}); // RR
    check_case({30,10,20}, {10,20,30}); // LR
    check_case({10,30,20}, {10,20,30}); // RL
    test_longer_insertion_seq(); //Longer insertion sequence test
    test_double(); //Test for inserting repeating values
    IntAVL t;
    for (int k=1;k<=127;++k) { assert(t.insert(k)); assert(t.check_invariant()); }
    assert(t.height() <= 8);
    assert(t.size() == 127);
    assert(!t.insert(64) && t.size()==127 && t.check_invariant());
    assert(t.insert(INT_MIN) && t.insert(INT_MAX) && t.check_invariant());
    std::set<int> oracle;
    IntAVL stress;
    unsigned x=2026;
    for (int i=0;i<3000;++i) {
        x = x*1664525U + 1013904223U;
        int key = static_cast<int>(x % 5000U) - 2500;
        const bool inserted=oracle.insert(key).second;
        assert(stress.insert(key)==inserted);
        assert(stress.check_invariant());
    }
    assert(stress.inorder()==std::vector<int>(oracle.begin(),oracle.end()));
    std::cout << "Week 10 AVL tests passed\n";
}
