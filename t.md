SY DATA STRUCTURES - I : EASY BEGINNER THEORY GUIDE (WITH EXAMPLES)
==============================================================================

HOW TO READ THIS GUIDE
------------------------------------------------------------------------------
Every topic below explains:
  1. WHAT IT IS (in plain everyday words)
  2. TINY EXAMPLE (so you can see it happen)
  3. WHY WE USE IT (for exam / viva answers)


==============================================================================
UNIT I : ARRAYS, SPARSE MATRIX, QUICK SORT & MERGE SORT
==============================================================================

1. C-STYLE STRINGS (1.cpp)
   What it is:
   A string in basic C/C++ is just a row of single letters stored in an
   array, ending with a special stop sign '\0' (called null terminator).

   Example: "CAT" in memory looks like:
     Index:   0     1     2     3
     Char:  ['C'] ['A'] ['T'] ['\0']

   How the 4 operations work:
   - Length: Start at index 0 and count until you hit '\0'. ("CAT" -> 3)
   - Copy:   Copy letter by letter until '\0', then add '\0' at the end.
   - Reverse: Put one finger on 'C' (start) and one on 'T' (end), swap them,
              and move inward. ("CAT" -> "TAC")
   - Concat: Copy first word, then stick the second word right where '\0'
             was, and put a new '\0' at the very end.

2. SPARSE MATRIX & TRANSPOSES (2.cpp, 3.cpp)
   What it is:
   Suppose you have a 100 x 100 table where almost everything is 0 (more than
   half the boxes are 0), and only 5 boxes have real numbers. Storing 10,000
   numbers wastes memory! So we ONLY write down the non-zero boxes.

   Tiny Example (3x3 matrix):
     0  5  0
     0  0  8       --> Almost all zeros = SPARSE MATRIX
     2  0  0

   Triplet Form (Row, Col, Value):
     Row 0 (Header): [ 3, 3, 3 ]  (means 3 rows, 3 cols, 3 non-zero items)
     Row 1:          [ 0, 1, 5 ]  (row 0, col 1 has value 5)
     Row 2:          [ 1, 2, 8 ]  (row 1, col 2 has value 8)
     Row 3:          [ 2, 0, 2 ]  (row 2, col 0 has value 2)

   Transpose (flipping rows into columns):
   - Simple Transpose (2.cpp):
     Check column 0 first, scan the whole list; then check column 1, scan
     the whole list... Slow because you re-scan the list for every column.
   - Fast Transpose (3.cpp):
     Count how many items are in each column first (rowTerms), figure out
     where each column will land (startingPos), then put every item straight
     into its exact final row in ONE pass! Much faster.

3. DIVIDE & CONQUER MIN / MAX (4.cpp)
   What it is:
   Instead of checking numbers one by one, split the list in half, find the
   smallest & largest in the left half, find them in the right half, and
   compare the winners. That "split -> solve -> combine" idea is called
   Divide and Conquer.

4. QUICK SORT vs MERGE SORT (4.cpp, 5.cpp)
   Both are fast sorting methods based on Divide and Conquer:

   - Quick Sort (4.cpp):
     1. Pick one number as a "pivot" (like the first number).
     2. Put everything smaller on its left, everything bigger on its right.
     3. Now that pivot is in its final chair! Repeat on left and right sides.
     - Usually very fast: O(n log n).
     - Catch: If the list is ALREADY sorted and you keep picking the ends,
       it splits unevenly (0 on one side, everything on the other) -> slow
       O(n^2).

   - Merge Sort (5.cpp):
     1. Keep cutting the list exactly in half until each piece has 1 item
        (1 item is already sorted!).
     2. Merge two sorted small lists into one bigger sorted list, comparing
        just the front items of both lists.
     - Always splits evenly in half, so it is ALWAYS fast: O(n log n), even
       in the worst case!
     - Downside: Needs extra temporary space to merge.


==============================================================================
UNIT II : LINKED LISTS & HASHING
==============================================================================

1. LINKED LISTS (6.cpp, 7.cpp, 8.cpp, 9.cpp)
   What it is:
   An array is like a row of lockers stuck together (fixed size).
   A Linked List is like a treasure hunt: each node holds DATA + an ARROW
   (pointer) telling you where the next node lives in memory.

     [10 | *-]---> [20 | *-]---> [30 | NULL]
     (head)

   Types used in your assignments:
   - Singly Linked List (7, 8, 9): Arrows go forward only.
   - Doubly Circular Linked List (6.cpp - Galaxy Multiplex):
     Each seat knows BOTH the seat before it (prev) and after it (next),
     and Seat 8 connects back to Seat 1 like a circle.
     We keep an array head[8] so Row 1..8 each has its own circular list.

   Pointer Manipulation Sort (7.cpp):
   Imagine 100 people standing in a line holding heavy boxes.
   - Value swap: Make two people swap their heavy boxes (slow).
   - Pointer manipulation: Don't move the boxes—just tell people who to
     stand behind (change only the .next arrows)! That's why pointer sort
     is better for large records.

   Polynomial Addition (9.cpp):
   Each node is one term like 5x^3 -> [5, 3 | *->]. Keep terms from highest
   power to lowest power. To add two polynomials, walk both lists together:
   if powers match, add the numbers; if one power is bigger, copy it first.

2. HASHING (10.cpp, 11.cpp)
   What it is:
   Imagine 10 lockers numbered 0 to 9. Instead of searching every locker to
   find Faculty ID 23, take the remainder: 23 % 10 = 3. Jump straight to
   locker 3! That remainder formula is called a Hash Function (MOD).

   Collision:
   What if Faculty ID 33 also wants locker 3 (33 % 10 = 3)? Locker 3 is busy!
   Two ways to fix this:

   - Linear Probing (10.cpp):
     Locker 3 is full? Just check locker 4, then 5, then 6... until you find
     an empty locker.
     Problem: Lots of items bunch up in one big clump (Primary Clustering).

   - Chaining Without Replacement (11.cpp):
     Suppose locker 3 is occupied by ID 12 (who originally wanted locker 2,
     not 3!). Now ID 23 arrives wanting locker 3.
     "Without replacement" means: DON'T kick ID 12 out of locker 3.
     Instead, put ID 23 in the next empty locker (say 4), and leave a note
     ("chain") linking keys that wanted 3 together so searching for 23 jumps
     straight along the chain!


==============================================================================
UNIT III : STACKS & QUEUES
==============================================================================

1. STACK = LIFO (Last In, First Out) (12.cpp, 13.cpp, 14.cpp)
   Real-life example: A stack of plates.
   You always put a new plate on TOP, and take a plate off the TOP.
   The last plate you put on is the first one you take off!

   - Infix vs Postfix (13.cpp):
     - Infix (what humans write):  2 + 3 * 4
       Problem for computers: needs bracket & priority rules (* before +).
     - Postfix (what computers love):  2 3 4 * +
       No brackets needed! Operators sit right after their numbers.

   - Evaluating Postfix (14.cpp) on "2 3 4 * +":
     1. See 2 -> push 2         Stack: [2]
     2. See 3 -> push 3         Stack: [2, 3]
     3. See 4 -> push 4         Stack: [2, 3, 4]
     4. See * -> pop 4 & 3, multiply = 12, push 12   Stack: [2, 12]
     5. See + -> pop 12 & 2, add = 14, push 14       Stack: [14] -> Answer!

     Watch out for minus/divide! In "9 5 -", 9 goes in first, 5 goes on top.
     First pop is 5 (right side), second pop is 9 (left side) -> 9 - 5 = 4!

2. QUEUE = FIFO (First In, First Out) (15.cpp, 16.cpp)
   Real-life example: A line at a ticket counter (16.cpp).
   First person in line gets served first!
   - Join at the back (REAR).
   - Leave from the front (FRONT).

   Circular Queue (15.cpp - Pizza Parlour):
   In a normal array line of 5 spots, if spots 0 and 1 get served and leave,
   spots 0 and 1 sit empty while REAR hits spot 4 and says "FULL!".
   A Circular Queue wraps REAR from spot 4 back around to spot 0 (using
   % maxSize) like a clock, so empty front spots get reused!


==============================================================================
UNIT IV : TREES & BINARY SEARCH TREES (BST)
==============================================================================

1. BINARY TREE vs BST (17.cpp - 21.cpp)
   - Binary Tree (20.cpp): Each node can have up to 2 children (left, right)
     in ANY arrangement.
   - Binary Search Tree / BST (17, 18, 19, 21): A binary tree with ONE rule:
       LEFT child is always SMALLER  <  NODE  <  RIGHT child is always BIGGER.

   Tiny BST Example:
            [50]
           /    \
        [30]    [70]
        /  \
      [20] [40]

   Because of that rule:
   - Minimum is always all the way LEFT (20). (19.cpp)
   - Maximum is always all the way RIGHT (70). (19.cpp)
   - Inorder traversal prints everything sorted: 20, 30, 40, 50, 70!

2. TREE TRAVERSALS (ways to visit every node):
   - Inorder   (Left -> Node -> Right) : 20, 30, 40, 50, 70  (Sorted!)
   - Preorder  (Node -> Left -> Right) : 50, 30, 20, 40, 70  (Root first)
   - Postorder (Left -> Right -> Node) : 20, 40, 30, 70, 50  (Children first)
   - Levelwise (BFS, 17.cpp)           : 50 | 30, 70 | 20, 40 (Floor by floor)

3. OTHER TREE CONCEPTS:
   - Leaf Node: A node with NO children (like 20, 40, 70 above).
   - Height: Number of floors from root to deepest leaf (3 floors above).
   - Mirror Image: Flip the tree left-to-right like looking in a mirror.
   - BST Delete (21.cpp):
     - Delete a leaf (like 20): Just erase it!
     - Delete node with 1 child: Connect its parent straight to its 1 child.
     - Delete node with 2 children (like 30): You can't leave a hole, so
       replace 30 with the next bigger number (40, leftmost in right side),
       then delete that duplicate 40.


==============================================================================
UNIT V : HEAPS & HEAP SORT
==============================================================================

1. WHAT IS A HEAP? (22.cpp, 23.cpp)
   A Heap is a tree packed neatly into an array (no gaps, filled top-to-bottom
   and left-to-right).

   - Max Heap (22.cpp): Every parent is BIGGER than its children.
     So the BIGGEST number in the whole heap is always at index 0 (top)!
   - Min Heap (23.cpp): Every parent is SMALLER than its children.
     So the SMALLEST number in the whole heap is always at index 0 (top)!

   Array Index Trick (no pointers needed!):
     For a node at index i:
       Parent      = (i - 1) / 2
       Left child  = 2 * i + 1
       Right child = 2 * i + 2

   - Insert: Put new item at the end, then bubble it UP ("Heapify Up") by
     swapping with its parent until the parent is bigger (Max Heap).
   - Delete Root: Take out index 0, put the LAST item in index 0, then push
     it DOWN ("Heapify Down") by swapping with its bigger child.

2. HEAP SORT (24.cpp)
   1. Turn the messy array into a Max Heap (biggest number rises to index 0).
   2. Swap index 0 (biggest) with the LAST spot so the biggest locks in at
      the end.
   3. Ignore that locked last spot, fix the smaller heap at index 0, and
      repeat until the whole array is sorted! Always O(n log n).


==============================================================================
UNIT VI : GRAPHS
==============================================================================

1. WHAT IS A GRAPH?
   Just dots (vertices/nodes) connected by lines (edges). Like cities and
   roads (each road can have a distance/weight).

   Two ways to store a graph in code:
   - Adjacency Matrix (25.cpp): A grid table. Put 1 if road exists, 0 if not.
     Easy to check, but wastes space if there are few roads.
   - Adjacency List (26, 27, 28): Each city has a small linked list of ONLY
     the cities it directly connects to. Saves memory!

2. BFS vs DFS (25.cpp)
   - BFS (Breadth-First Search): Like ripples in water—visit all neighbors
     1 step away first, then 2 steps away, etc. Uses a QUEUE.
   - DFS (Depth-First Search): Like exploring a maze—keep walking forward
     down one path until you hit a dead end, then step back and try another
     turn. Uses RECURSION (or a STACK).

3. MINIMUM SPANNING TREE - MST (26.cpp, 27.cpp)
   Goal: Connect ALL cities using roads with the SMALLEST total road cost
   (no loops/cycles allowed, so V cities need exactly V - 1 roads).

   - Prim's Algorithm (26.cpp):
     Start at city 0. Always pick the cheapest road that connects ANY city
     you already reached to a NEW city you haven't reached yet. Repeat until
     all cities are connected.

   - Kruskal's Algorithm (27.cpp):
     List ALL roads from cheapest to most expensive. Pick the cheapest road
     one by one—ONLY add it if those two cities aren't already connected
     (adding it wouldn't form a loop/cycle).

4. DIJKSTRA'S SHORTEST PATH (28.cpp)
   Goal: Find the shortest total distance from ONE starting city (src) to
   a target city (dest).
   How it works:
   - Start with distance 0 to src and "infinity" (999999) to everywhere else.
   - Always pick the closest unvisited city u. Its distance is now final!
   - Check every neighbor of u: if going THROUGH u is shorter than what we
     knew before, update that neighbor's distance (this is called Relaxation).
   - Important rule: Only works when all road weights are >= 0 (no negative
     distances!).
