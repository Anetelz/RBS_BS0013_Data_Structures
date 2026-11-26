# Week 10 Reflection   
   
1. Draw a left rotation when the pivot has a **nonempty left subtree** B. Why must B become the old root's right subtree?   
            X                                 Y
          /    \                            /   \
         A      Y            ->            X     C         
              /   \                       /  \
             B     C                     A    B
           
B must become the old roots right subtree to preserve the pivot's left subtre, as the old root becomes the new left child of the pivot after the left rotation.

2. Why must the old root's cached height be refreshed before the promoted pivot's height?   
Because the trees height is calculated recursively. The old roots height will impact the promoted pivots height. 

3. Give one LR and one RL insertion sequence; identify each individual rotation.   
 LR example: 40, 5, 20 -> 40, 20, 5 -> 20, 5, 40
 RL example: 5, 40, 20 -> 5, 20, 40 -> 20, 5, 40

4. Why is checking only the root's balance factor not enough?  
The root can be balanced even when one or both of its subtrees contain unbalanced nodes. If only the roots balance factor (BF) was checked, then, even in case that the roots child nodes form equal (or different by 1) height linked lists, the unbalanced tree could be mistaken as a balanced tree. For it to be a balanced tree, every node must have a balance factor or -1 <= BF <= 1.

5. State worst-case time and auxiliary space for AVL search and recursive insert. Why does a constant-time rotation not make insertion constant-time?     
For search and recursive insert the worst-case time complexity is O(log n), worst-case auxiliary space cost is also O(log n).
Insertion time is not constant because the algorithm still needs to traverse the tree and find the appropriate spot for inserting the new node.

6. Why can AVL deletion require more than one ancestor to be rebalanced?    
Deletion affects the tree size and can affect the balance factor of the parent. If the parent is rebalanced, it could still affect the balance factor of its predecesor, and so on.

   
**Two additional tests implemented:**   
   
- Test A: test_longer_insertion_seq()
- Test B: test_double()
