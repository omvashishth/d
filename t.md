SY DATA STRUCTURES - I : QUICK THEORY & VIVA REVISION GUIDE
==============================================================================

QUICK FILE INDEX (1-28)
------------------------------------------------------------------------------
Unit I   (Arrays)     : 1 String Ops | 2 Sparse+Simple | 3 Fast Transpose
                        4 Quick Sort + Min/Max | 5 Merge Sort (Employees)
Unit II  (LL & Hash)  : 6 Multiplex | 7 Appointments | 8 Sports Sets
                        9 Poly Add  | 10 Linear Probing | 11 Chaining w/o Rep
Unit III (Stack/Queue): 12 Stock Stack | 13 Infix->Postfix | 14 Eval Postfix
                        15 Pizza Circular Queue | 16 Ticket Passenger Queue
Unit IV  (Trees/BST)  : 17 BST Levelwise | 18 Count/Height/Mirror | 19 Min/Max
                        20 BT Non-Recursive Ops | 21 BST Delete
Unit V   (Heaps)      : 22 Max Heap | 23 Min Heap | 24 Heap Sort
Unit VI  (Graphs)     : 25 Adj Matrix BFS/DFS | 26 Prim's | 27 Kruskal's
                        28 Dijkstra's Shortest Path


==============================================================================
UNIT I : ARRAYS, SPARSE MATRICES, QUICK SORT & MERGE SORT
==============================================================================

1. C-Style Strings (1.cpp)
   - Stored as 1D char array ending with null character '\0' (ASCII 0).
   - Length: count chars until '\0'. Reverse: swap from both ends inward.
   - Copy/Concat: copy characters manually and always end with '\0'.

2. Sparse Matrix (2.cpp, 3.cpp)
   - Sparse Matrix: Matrix where more than half (> 50%) of cells are 0.
   - Triplet (3-Tuple) Form: Stores only non-zero entries as (row, col, val).
     Row 0 is the header: (total rows, total cols, total non-zero terms).
   - Simple Transpose: For each column c = 0..cols-1, scan all n terms and
     copy matches with (row, col) swapped. Time: O(cols * terms).
   - Fast Transpose: Uses two helper arrays:
       1) rowTerms[c]    = count of terms in column c
       2) startingPos[c] = starting index of row c in transpose
          (startingPos[0] = 1; startingPos[i] = startingPos[i-1] + rowTerms[i-1])
     Places every term in ONE pass. Time: O(cols + terms).

3. Divide and Conquer Min/Max (4.cpp)
   - Base: 1 item => min=max=item; 2 items => 1 comparison.
   - Recursive: Split in half, find (min, max) of both halves, combine.
   - Comparisons: ~3n/2 - 2 (fewer than 2n - 2 in linear scan). Time: O(n).

4. Quick Sort vs Merge Sort (4.cpp, 5.cpp)
   - Quick Sort:
     - Picks a pivot (4.cpp uses arr[low]), partitions smaller/equal left,
       larger right, recurses on both sides.
     - Best/Avg: O(n log n) | Worst (sorted input): O(n^2)
     - Space: O(log n) avg / O(n) worst stack | In-place | Unstable
   - Merge Sort:
     - Splits array in half every time (log2(n) levels), merges sorted halves
       in O(n) per level using temporary array.
     - Best/Avg/Worst: ALWAYS O(n log n) | Space: O(n) | Stable
     - Why faster than Bubble/Selection/Insertion: never degrades to O(n^2).


==============================================================================
UNIT II : LINKED LISTS & HASHING
==============================================================================

1. Linked List Types
   - Singly LL: Only next pointer; last->next = NULL (9.cpp).
   - Doubly Circular LL: Both prev and next; tail->next = head and
     head->prev = tail (6.cpp: 8 rows, head[8] gives O(1) row access).

2. Appointment Scheduler & Pointer Manipulation Sort (7.cpp)
   - Overlap Check: Slots [s, e) and [a, b) overlap unless (e <= a || s >= b).
   - Value Swap Sort vs Pointer Manipulation Sort:
     - Value swap copies data inside nodes (slow if structs are huge).
     - Pointer manipulation changes ONLY .next links to reorder nodes.

3. Sets with Linked Lists (8.cpp)
   - Set has NO duplicates (checked via exists() before insert).
   - Intersection: A AND B. Symmetric Difference: (A - B) OR (B - A).
   - Inclusion-Exclusion: |A OR B| = |A| + |B| - |A AND B|.
   - Neither = total - |A OR B|.

4. Polynomials with Linked Lists (9.cpp)
   - Each node stores (coeff, exp) in descending exponent order.
   - Addition merges two sorted lists by comparing exponents: larger copied
     first; equal exponents add coefficients.

5. Hashing (10.cpp, 11.cpp)
   - MOD / Divide Hash Function: home = (id % n + n) % n.
   - Load Factor (alpha) = (stored keys) / (table size n).
   - Collision: Two different IDs mapping to the same home index.
   - Linear Probing (10.cpp): Probe (home + i) % n until empty (-1).
     - Drawback: Primary clustering (long chains of occupied cells).
     - Search stops early if it hits an empty slot (-1).
   - Chaining Without Replacement (11.cpp):
     - If home is occupied (even by a foreign key from another hash), do NOT
       move the occupant out.
     - Probe linearly to next free slot pos, place new key there, and link
       the tail of home's chain (chain field) to pos.
     - Search jumps straight along chain links instead of probing every cell.
   - Average Time (alpha < 0.7): O(1) | Worst Case: O(n).


==============================================================================
UNIT III : STACKS & QUEUES
==============================================================================

1. Stack (LIFO - Last In, First Out) (12.cpp)
   - Linked Stack operations (record/push, remove/pop, latest/peek, isEmpty)
     all run at top in O(1) time with no fixed capacity.

2. Infix, Postfix (RPN) & Evaluation (13.cpp, 14.cpp)
   - Infix: a + b | Postfix (RPN): a b + (no brackets needed for evaluation).
   - Precedence: '^' (3) > '*', '/' (2) > '+', '-' (1).
   - Associativity:
     - + - * / are left-to-right: pop stack operators with prec >= current.
     - ^ is right-to-left: pop ONLY strictly higher prec > current.
   - Postfix Evaluation (14.cpp):
     - Scan left-to-right. Push digits (ch - '0').
     - On operator: pop op2 FIRST (right), op1 SECOND (left), push
       (op1 <op> op2). Notice order matters for '-' and '/'.

3. Queues (FIFO - First In, First Out) (15.cpp, 16.cpp)
   - Linear Array Queue wastes freed front slots after dequeues.
   - Circular Queue (15.cpp): Wraps indices with (idx + 1) % maxSize.
     - Empty: front == -1 | Full: (rear + 1) % maxSize == front.
     - Enqueue & Dequeue: O(1).
   - Linked Queue (16.cpp): front removes, rear inserts, dynamic size, O(1).


==============================================================================
UNIT IV : TREES & BINARY SEARCH TREES (BST)
==============================================================================

1. Binary Tree vs BST
   - Binary Tree: Each node has at most 2 children (left, right).
   - BST Property: (all left subtree keys) < node < (all right subtree keys).
   - Leaf Node: Node with left == NULL and right == NULL.
   - Skewed BST: Chain of height n when keys are inserted sorted; degrades
     search/insert/delete from O(log n) to O(n).

2. Traversals (17.cpp, 18.cpp, 20.cpp)
   - Inorder   (L - Root - R) : Prints BST keys in sorted ascending order.
   - Preorder  (Root - L - R) : Root first; useful to copy/serialize tree.
   - Postorder (L - R - Root) : Children before parent; used in freeTree().
   - Level-Order (BFS, 17.cpp): Uses a Queue (top to bottom, left to right).
   - Non-Recursive Preorder (20.cpp): Uses a Stack; push right BEFORE left
     so left pops first.

3. BST Operations (18.cpp, 19.cpp, 21.cpp)
   - Height: 1 + max(height(left), height(right)) (empty = 0, single = 1).
   - Mirror Image: Swap left & right pointers at every node (reverses inorder).
   - Min / Max (19.cpp): Leftmost node = Min, Rightmost node = Max in O(h).
   - BST Delete (21.cpp) - 3 Cases:
     1) 0 children (leaf): delete node, return NULL.
     2) 1 child: bypass node by returning its non-NULL child.
     3) 2 children: replace value with Inorder Successor (minimum node in
        right subtree), then delete that successor from right subtree.


==============================================================================
UNIT V : HEAPS & HEAP SORT
==============================================================================

1. Binary Heap Rules (22.cpp, 23.cpp)
   - A heap is a Complete Binary Tree stored in a 0-indexed array:
     - Parent(i)      = (i - 1) / 2
     - Left Child(i)  = 2 * i + 1
     - Right Child(i) = 2 * i + 2
   - Max Heap: Parent >= Children -> Max is always at arr[0] in O(1).
   - Min Heap: Parent <= Children -> Min is always at arr[0] in O(1).
   - Insert (Heapify Up): Add at end, swap up with parent -> O(log n).
   - Delete Root (Heapify Down): Move last item to arr[0], swap down with
     larger (Max Heap) or smaller (Min Heap) child -> O(log n).

2. Heap Sort (24.cpp)
   - Phase 1 (Build Max Heap): Start at last non-leaf (n/2 - 1) down to 0,
     heapify each. Takes O(n) linear time.
   - Phase 2 (Extract): Swap arr[0] with arr[i] (i = n-1 down to 1) and
     heapify(0) on remaining size i. Takes O(n log n).
   - Total Time: O(n log n) ALWAYS (best, avg, worst) | Space: O(log n) stack.


==============================================================================
UNIT VI : GRAPHS
==============================================================================

1. Graph Representations (25.cpp - 28.cpp)
   - Adjacency Matrix (25.cpp): V x V table. Edge check O(1), Space O(V^2).
     Best for dense graphs.
   - Adjacency List (26-28.cpp): Array of linked lists. Space O(V + E).
     Best for sparse graphs.

2. BFS vs DFS (25.cpp)
   - BFS: Uses Queue, visits level-by-level, finds shortest hops in
     unweighted graphs. Time on Matrix: O(V^2) (O(V + E) on List).
   - DFS: Uses Recursion/Stack, goes deep before backtracking. Time: O(V^2).

3. Spanning Tree & MST (26.cpp, 27.cpp)
   - Spanning Tree: Connects all V vertices with V - 1 edges and NO cycles.
   - MST: Spanning tree with minimum sum of edge weights.
   - Prim's Algorithm (26.cpp):
     - Grows one tree from vertex 0, picking the cheapest edge from visited
       to unvisited vertices. Time (array scan): O(V^2).
   - Kruskal's Algorithm (27.cpp):
     - Extracts unique edges (u < v), sorts edges by weight, adds cheapest
       edge that does NOT form a cycle (checked via findParent roots).
     - Cycle exists iff findParent(u) == findParent(v).

4. Dijkstra's Shortest Path (28.cpp)
   - Greedy single-source shortest path; works ONLY for non-negative weights.
   - Picks unvisited vertex u with minimum dist[u], marks visited, and
     relaxes neighbors: if dist[u] + w < dist[v], update dist[v] and parent[v].
   - Time (array scan): O(V^2). Reconstructs path backward via parent[].


==============================================================================
MASTER COMPLEXITY SUMMARY
==============================================================================
Algorithm / Operation         Best        Average     Worst       Space
------------------------------------------------------------------------------
Simple Transpose              O(c*t)      O(c*t)      O(c*t)      O(t)
Fast Transpose                O(c+t)      O(c+t)      O(c+t)      O(c+t)
Divide & Conquer Min/Max      O(n)        O(n)        O(n)        O(log n)
Quick Sort                    O(n log n)  O(n log n)  O(n^2)      O(log n)/O(n)
Merge Sort                    O(n log n)  O(n log n)  O(n log n)  O(n)
Hash Insert / Search          O(1)        O(1)        O(n)        O(n)
Infix->Postfix / Eval         O(n)        O(n)        O(n)        O(n)
Circular Queue Enq / Deq      O(1)        O(1)        O(1)        O(n)
BST Search / Insert / Delete  O(log n)    O(log n)    O(n)        O(h)
Heap Insert / Delete Root     O(log n)    O(log n)    O(log n)    O(n)
Heap Sort                     O(n log n)  O(n log n)  O(n log n)  O(log n)
BFS / DFS (Adj Matrix)        O(V^2)      O(V^2)      O(V^2)      O(V^2)
Prim's / Dijkstra (no heap)   O(V^2)      O(V^2)      O(V^2)      O(V+E)


==============================================================================
TOP 10 QUICK VIVA QUESTIONS & ANSWERS
==============================================================================
1. Why is Fast Transpose faster than Simple Transpose?
   -> Simple Transpose scans all n terms for every column O(cols * n); Fast
      Transpose precomputes starting positions and places every term in 1 pass
      O(cols + n).

2. Why does Merge Sort guarantee O(n log n) while Quick Sort can hit O(n^2)?
   -> Merge Sort always splits at the exact midpoint; Quick Sort's pivot can
      split unevenly (1 and n-1) on already-sorted input.

3. Why sort appointments using pointer manipulation instead of swapping data?
   -> Swapping links takes O(1) pointer updates regardless of how large each
      appointment record is.

4. Difference between Linear Probing and Chaining Without Replacement?
   -> Linear Probing scans sequentially past unrelated keys; Chaining Without
      Replacement links keys of the same hash via chain indices without
      displacing foreign occupants at home.

5. Why does Postfix need no parentheses?
   -> Operator order is uniquely fixed by position; evaluation simply scans
      left-to-right with one stack.

6. Why pop op2 first and op1 second during Postfix evaluation?
   -> In "a b -", 'a' was pushed first and 'b' second, so 'b' (op2) is on top
      of the stack; doing op1 - op2 gives a - b.

7. Why Circular Queue instead of Linear Array Queue?
   -> In a linear array queue, slots freed at the front cannot be reused once
      rear hits the end; circular wrap-around reuses them.

8. How do you delete a BST node with two children?
   -> Replace its value with its Inorder Successor (smallest node in its right
      subtree) or Inorder Predecessor, then delete that successor node.

9. Why does Build Max Heap start from index (n/2 - 1) down to 0?
   -> Indices n/2 to n-1 are leaf nodes, which are already valid 1-node heaps.

10. When does Dijkstra's algorithm fail?
    -> When the graph contains negative edge weights (greedy finalization of
       the closest node assumes adding more edges cannot reduce cost).
