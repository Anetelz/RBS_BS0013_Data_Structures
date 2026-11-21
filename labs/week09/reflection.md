# Week 9 Reflection — BST

1. **Global invariant:** Give one tree that passes immediate parent/child ordering checks but violates the BST invariant.     
40,24,52,11,64,13,70
           
2. **Pointer semantics:** Explain why Node*& is useful when inserting into an empty tree or deleting the root.   
Node*& is a reference to a pointer that stores the address of the node. If the tree is empty and root is nullptr, the new node can be directly inserted by assigning the new node's address to the root. The root value can also be directly updated when deleting the root. If Node* was used instead of Node*&, it would be only be possible to update the local copy of the pointer in the specific funciton, rather than updating the original pointer in the tree.

3. **Deletion trace:** Start with 50,30,70,20,40,60,80. Delete 50 using the inorder successor. Identify exactly which node is freed.   
The node with the value 60 is freed after the value 60 gets copied to the root node.

4. **Complexity:** State contains, insert and erase costs in h and in n for a well-shaped versus degenerate BST. Distinguish iterative search space from recursive operation space.   
For a well-shaped BST h = O(log n) and for a degenerate BST h = O(n).
Contains, insert and erase have the time complexity of O(h).
Space complexity for iterative contains() is O(1). For recursive insert and erase the space complexity is O(h).

5. **Height:** Compare insertion orders [4,2,6,1,3,5,7] and [1,2,3,4,5,6,7]; why does a plain BST not guarantee logarithmic time?    
A plain BST does not guarantee logaritmic time because it is O(h) and depends on the height of the tree. The insertion order matters in this case. The first insertion order creates a well-shaped BST with a height of log n, the second insertion order creates a degenerate BST with a height of n. 

6. **Ownership and production:** Why is this raw-pointer tree noncopyable? Explain one benefit of std::set<int> in production C++.    
This raw-pointer tree is noncopyable because only the root pointer value would be copied, not the actual nodes. That would result in the original and copy pointing to the same nodes.
std::set<int> automatically maintains a sorted order of nodes and balances its search tree, providing logarithmic height and time complexity for search, insertion, and deletion.
