# Week 8 Reflection — Heap and Priority Queue

Answer concisely after your implementation passes the tests.

1. **Representation.** How can a `std::vector` represent a complete binary tree without storing child pointers?   
A complete binary tree can be represented using arrays and storing the child and parent nodes at appropriate array indexes. Each parent node index should be calculated using the formula `(childIndex - 1) / 2`, while the child node indexes of this parent node should be calculated with the formulas `2 * parentIndex + 1` and `2 * parentIndex + 2`. 

2. **Invariant.** State the shape invariant and heap-order invariant separately. Why does satisfying the heap-order invariant not make the whole vector sorted?   
The shape invariant states that if size is n, live elements should occupy exactly `n-1`.      
Heap-order invariant states that for every parent-child edge in a max heap, the parent value must be larger or equal to the child value, the root should store the maximum value. For min heap the parent value should be smaller or equal to the child value, the root should store the minimum value.      
Satisfying the heap-order invariant does not mean sorting the vector. Only the parent node values and their child node values are compared.

3. **Complexity.** Explain why sift-up and sift-down inspect at most `Θ(log n)` tree levels. Also state the vector-reallocation qualification for an individual `push()`.   
At most O(log n) tree levels are inspected because only one path of parent and child nodes is inspected per sift-up or sift-down operation. Vector-reallocation cost for an individual `push()` is O(n).


4. **Heapify.** Why can bottom-up heap construction run in `Θ(n)` even though one sift-down can cost `O(log n)`?  
The bottom-up heap construction sift-down process starts at the last internal node and then continues while moving toward the root. The leaves already satisfy the heap-order invariant and are ignored. Additionally, not all of the sift-down operations cost O(log n), the number of nodes decreases exponentially as their possible sift-down cost increases and becomes closer to log n.


5. **Library comparison.** Give one reason to use `std::priority_queue` in production code and one reason implementing `BinaryHeap<T>` is pedagogically useful.
`std::priority_queue` is a reliable, well-tested option for using a heap structure without needing to create it yourself. Implementing `BinaryHeap<T>` is pedagogically useful as it helps to understand the internral work of heap operations.

