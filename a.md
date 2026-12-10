SY DATA STRUCTURES - I : QUICK ALGORITHM REVISION SHEET (ALL 28 QUESTIONS)
==============================================================================

HOW TO USE THIS SHEET
------------------------------------------------------------------------------
Each question has the short, easy-to-remember core steps you need to write
the algorithm or explain it in a viva. Keep in mind: 3-4 key steps per topic!


==============================================================================
ASSIGNMENT 1 : UNIT I - ARRAYS
==============================================================================

1. Basic String Operations (1.cpp)
   - Length : Count chars from index 0 until '\0'.
   - Copy   : Copy chars one by one from src to dest until '\0'; add '\0'.
   - Reverse: Two pointers at start (0) and end (len-1); swap & move inward.
   - Concat : Copy first string into res, then append second string, add '\0'.

2. Sparse Matrix & Simple Transpose (2.cpp)
   - Sparse Check: Count zeros; sparse if zeros > (rows * cols) / 2.
   - Triplet Form: Row 0 = (rows, cols, nonZero); rows 1..k = (row, col, val).
   - Simple Transpose: Swap rows/cols in row 0. Then loop col = 0..cols-1,
     scan entire triplet list and copy matches with (row, col) swapped.

3. Fast Transpose (3.cpp)
   - Row 0 = (cols, rows, terms).
   - Step 1: Count items in each original column -> rowTerms[].
   - Step 2: Prefix sum -> startingPos[0] = 1;
             startingPos[i] = startingPos[i-1] + rowTerms[i-1].
   - Step 3: For each entry, look up startingPos[col], place swapped entry
             there, and increment startingPos[col] by 1.

4. Quick Sort + Divide & Conquer Min/Max (4.cpp)
   - Min/Max: Base 1 item -> min=max=item; 2 items -> 1 compare. Else split
     at mid, solve left & right recursively, pick smaller min & larger max.
   - Quick Sort: Pick first element as pivot. Move i right (> pivot), move j
     left (<= pivot); swap i & j while i < j. When crossed, swap pivot with
     j (print pass). Recurse on left (low..j-1) and right (j+1..high).

5. Merge Sort Employees (5.cpp)
   - Compute avg = (height + weight) / 2 for each employee.
   - Divide: If low < high, split at mid and sort left & right recursively.
   - Merge: Compare front items of left and right halves, copy smaller avg
     into temp[], then copy leftovers back to main array. Always O(n log n).


==============================================================================
ASSIGNMENT 2 : UNIT II - LINKED LISTS & HASHING
==============================================================================

6. Galaxy Multiplex - 8x8 Doubly Circular LL (6.cpp)
   - Create: Array head[8]. For each row, link 8 Seat nodes doubly &
     circularly (tail->next = head[r], head[r]->prev = tail); mark some
     seats booked.
   - Display: Walk all 8 seats per row; print seat no if booked == 0.
   - Book / Cancel: Jump to head[row-1], step (seat-1) times, toggle booked.

7. Appointment Scheduler (7.cpp)
   - Available: Copy booked slots to temp arrays, sort temp arrays, scan from
     9:00 to 17:00 printing gaps >= MIN_DUR.
   - Book: Validate 9..17, duration 1..3 hrs, and no overlap; append node.
   - Cancel: Validate bounds, find matching (start, end), unlink & delete.
   - Sort Data: Nested loop swapping start/end values.
   - Sort Pointers: Build new sorted list by relinking only .next pointers.

8. Sports Sets Using Linked Lists (8.cpp)
   - Insert unique rolls into Set A (Cricket) and Set B (Football).
   - Both: Walk A; if roll exists in B, add to both.
   - Either not both: Add items of A not in B, plus items of B not in A.
   - Neither: total - (countA + countB - countBoth).

9. Polynomial Addition (9.cpp)
   - Insert Term: Keep nodes sorted descending by exp; if exp matches, add
     coeffs.
   - Add: Two pointers p1, p2. Copy larger exp first; if exp equal, add
     coeffs and advance both; append remaining terms.

10. Faculty Hash Table - Linear Probing (10.cpp)
    - Hash: home = (id % n + n) % n.
    - Insert: Start at home, step (home + i) % n until empty (-1) slot.
    - Search: Start at home, step forward; stop early if empty (-1), return
      if id matches.

11. Faculty Hash Table - Chaining Without Replacement (11.cpp)
    - Insert: If home empty, store there. Else probe linearly for free slot
      pos (do NOT displace foreign key at home). Find existing chain head for
      home (stopping before pos), walk to chain end (-1), link chain = pos.
    - Search: Find chain start for home, then follow only chain links.


==============================================================================
ASSIGNMENT 3 : UNIT III - STACK & QUEUE
==============================================================================

12. Stock Price Tracker - Linked Stack (12.cpp)
    - isEmpty(): top == NULL.
    - record(p): New node -> next = top; top = new node.
    - remove(): Save top->price, move top = top->next, delete old top.
    - latest(): Return top->price.

13. Infix to Postfix (13.cpp)
    - Scan left to right:
      - Operand -> output directly.
      - '('     -> push to stack.
      - ')'     -> pop to output until '(', then pop '('.
      - Op      -> pop stack ops with higher precedence (or equal if op != '^'),
                   then push current op.
    - Pop all remaining operators at end. Print symbol, stack, output per step.

14. Evaluate Postfix (14.cpp)
    - Scan left to right:
      - Digit    -> push (ch - '0').
      - Operator -> pop op2 (right), pop op1 (left), compute (op1 op op2),
                    push result back.
    - Final stack top is the answer.

15. Pizza Parlour - Circular Queue (15.cpp)
    - Full: (rear + 1) % maxSize == front | Empty: front == -1.
    - Place Order: If empty set front=rear=0, else rear=(rear+1)%maxSize; store.
    - Serve Order: Read front; if front==rear reset to -1, else
      front=(front+1)%maxSize.

16. Ticket Agent Passenger Queue - Linked Queue (16.cpp)
    - Insert Rear: Append node at rear (if empty front=rear=n); total++.
    - Display Front: Print front->name.
    - Remove Front: Move front = front->next (if NULL set rear=NULL); total--.
    - Exit: Print total remaining passengers.


==============================================================================
ASSIGNMENT 5 : UNIT IV - TREES & BST
==============================================================================

17. BST Create, Insert & Levelwise Display (17.cpp)
    - Insert: NULL -> create node; val < root -> go left; val > root -> right.
    - Levelwise: Enqueue root. While queue not empty, take levelSize = count,
      pop that many nodes, print & enqueue their non-NULL left/right children.

18. BST Count Nodes, Height & Mirror (18.cpp)
    - Count : 0 if NULL, else 1 + count(left) + count(right).
    - Height: 0 if NULL, else 1 + max(height(left), height(right)).
    - Mirror: Swap left and right pointers, then mirror(left) & mirror(right).

19. BST Find Minimum & Maximum (19.cpp)
    - Min: Walk root = root->left until left == NULL.
    - Max: Walk root = root->right until right == NULL.

20. Binary Tree Non-Recursive Operations (20.cpp)
    - Inorder  : Push all left nodes; pop, print, move to right child.
    - Preorder : Push root; pop, print, push RIGHT first then LEFT.
    - Leaves   : Push root; pop, if left==NULL && right==NULL count++; push kids.
    - Mirror   : Push root; pop, swap left & right, push non-NULL children.

21. BST Delete (21.cpp)
    - Search key recursively. Once found:
      - 0 children: delete node, return NULL.
      - 1 child   : delete node, return its 1 child.
      - 2 children: find leftmost node in right subtree (inorder successor),
        copy its value here, then delete successor from right subtree.


==============================================================================
ASSIGNMENT 7 : UNIT V - HEAPS
==============================================================================

22. Max Heap Using Array (22.cpp)
    - Insert: Place at end (size++), bubble UP while arr[i] > arr[(i-1)/2].
    - Delete Root: Move last item to arr[0] (size--), push DOWN swapping with
      larger child (2i+1 or 2i+2).
    - Max: Return arr[0].

23. Min Heap Using Array (23.cpp)
    - Insert: Place at end (size++), bubble UP while arr[i] < arr[(i-1)/2].
    - Delete Root: Move last item to arr[0] (size--), push DOWN swapping with
      smaller child.
    - Min / Max: Min is arr[0]; scan arr[0..size-1] for Max.

24. Heap Sort (24.cpp)
    - Build Max Heap: Heapify from index (n/2 - 1) down to 0.
    - Extract Pass by Pass: For i = n-1 down to 1, swap arr[0] & arr[i],
      heapify(i, 0) on smaller size i, print pass. Count comparisons & swaps.


==============================================================================
ASSIGNMENT 9 : UNIT VI - GRAPHS
==============================================================================

25. Graph Adjacency Matrix BFS & DFS (25.cpp)
    - Matrix: Set adj[u][v] = adj[v][u] = 1.
    - BFS: Mark start visited, enqueue. Pop u, print, enqueue unvisited 1s.
    - DFS: Mark u visited, print, recurse immediately on each unvisited 1.

26. Prim's MST - Adjacency List (26.cpp)
    - key[] = INF (key[0] = 0), parent[] = -1, vis[] = 0.
    - Repeat n times: pick unvisited u with smallest key[u], mark vis[u] = 1,
      for each neighbor t: if !vis[t->v] && t->w < key[t->v], update key &
      parent[t->v] = u. Print edges & sum.

27. Kruskal's MST - Adjacency List (27.cpp)
    - Extract unique edges (u < v) from adj lists, sort ascending by weight.
    - Set parent[i] = i. For each edge: find roots pu, pv; if pu != pv,
      add edge to MST and merge (parent[pv] = pu). Stop at n - 1 edges.

28. Dijkstra's Shortest Path - Adjacency List (28.cpp)
    - dist[] = INF (dist[src] = 0), vis[] = 0, parent[] = -1.
    - Repeat n times: pick unvisited u with smallest dist[u], mark vis[u]=1,
      relax neighbors: if dist[u] + t->w < dist[t->v], update dist & parent.
    - Trace parent[] backward from dest to src to print path.
