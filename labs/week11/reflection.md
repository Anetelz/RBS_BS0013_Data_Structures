# Week 11 — Reflection

1. State worst-case time for edge lookup, insertion and removal for both representations; justify the duplicate-check cost.   
For the adjacency matrix graph the worst-case time for edge lookup is O(1), for insertion O(1), for removal O(1).    
For the adjacency list graph the worst-case time for edge lookup is O(n), for insertion O(n), for removal O(n), where n is the number of vertices.    
Duplicate-check ensures that the same edge is not inserted or counted more than once, 

2. Explain why sorted `neighbors` output costs more than raw list iteration. Compare with matrix row scanning.  
Raw list iteration in adjacency list only requires to go through each neighbor vertex and costs O(e), while the sorted neighbors output involves sorting the neighbor vertices, which in itself cannot be done in just O(e) time. In this case e is the number of edges for the specific vertex.
Matrix row scanning requires to check the entire row of vertices, which costs O(n). Here n is the number of vertices.

3. For V=10,000 and E=20,000, estimate byte-matrix cell memory and directed-list adjacency entries (ignore container overhead). Which representation would you choose for frequent neighbour scans?     
The adjacency matrix representation could take 100000000 entries and directed-list adjacency representation could take only 20000 entries, since for a directed graph each edge would only need to be entered once. I would choose to use adjacency list, which uses less memmory for a sparse graph like this.

4. What invariant fails if an undirected insertion updates only one endpoint? How does a self-loop affect logical edge count?   
If an undirected insertion updates only one endpoint, the symmetry invariant would fail, as for an undirected graph both vertices connected by an edge should have a record of having an edge to the other vertex.    
For a self-loop the edge should be counted as one logical edge.

5. Describe one test that distinguishes a directed graph from an undirected graph.   
If an edge will be created from vertex 0 to vertex 1, then for a directed graph, the edge will be recorded only once, for vertex 0. However, for an undirected graph, the edge will be recorded twice, for vertex 0 and for vertex 1. Checking whether an edge from 1 to 0 exists after adding only the edge from 0 to 1, could be a suitable test for checking whether the graph is directed or undirected.
