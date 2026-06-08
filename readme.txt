Assignment 2: K-d Trees

/* *****************************************************************************
 *  Describe the Node data type you used to implement the
 *  2d-tree data structure.
 **************************************************************************** */

The node contains a point2d object and value. It also has a pointer to the left and right nodes for the tree structure.

/* *****************************************************************************
 *  Describe your method for range search in a k-d tree.
 **************************************************************************** */
I have used recursion. First base case returns vector if current node is null or if the rectangle of the node doesn't intersect query rectangle. then if the pt of the node is a part of the rectangle then it adds it to the vector. Then it recursively searches through the left and right subtrees of the node and returns vector of points in range.


/* *****************************************************************************
 *  Describe your method for nearest neighbor search in a k-d tree.
 **************************************************************************** */
the base case returns the current best result if current node is null or if the current result is closer to query than the distance between query and current nodes rectangle. if current nodes point is closer to query than current result then result is updated with the new point. then it recursively searches the subtree which contains the point and then the other one and returns result.

/* *****************************************************************************
 *  How many nearest-neighbor calculations can your PointST implementation
 *  perform per second for input1M.txt (1 million points), where the query
 *  points are random points in the unit square?
 *
 *  Fill in the table below, rounding each value to use one digit after
 *  the decimal point. Use at least 1 second of CPU time. Do not use -Xint.
 *  (Do not count the time to read the points or to build the 2d-tree.)
 *  (See the checklist for information on how to do this)
 *
 *  Repeat the same question but with your KdTreeST implementation.
 *
 **************************************************************************** */


                 # calls to         /   CPU time     =   # calls to nearest()
                 client nearest()       (seconds)        per second
                ------------------------------------------------------
PointST:           1000            /    5.75952    =   173.7

KdTreeST:         10000              /    9.38753 =   1065.2

Note: more calls per second indicates better performance.

/* *****************************************************************************
 *  Suppose you wanted to add a method numberInRange(RectHV rect) to your
 *  KdTreeST, which should return the number of points that are inside rect
 *  (or on the boundary), i.e. the number of points in the iterable returned by
 *  calling range(rect).
 *
 *  Describe a pruning rule that would make this more efficient than the
 *  range() method. Also, briefly describe how you would implement it.
 *
 *  Hint: consider a range search. What can you do when the query rectangle
 *  completely contains the rectangle corresponding to a node?
 **************************************************************************** */
 I would implement it same as range method but instead of empty vectors it starts with int count = 0. and when anything is found we increment it. the pruning rule will be added that if rectangle of a subtree is completely in query rectangle we add size of its subtree to count for which we would need to add a size variable to each node. after adding it we dont need to explore that subtree further so we can return .
/* *****************************************************************************
 *  Describe your unit test results
 **************************************************************************** */
Overall Test Status:<in one sentence>. the kd tree is more than 6 times faster than the pointst

Specific Test Cases:
1. **BasicKdTreeTest:** Passed.
2. **ModerateKdTreeTest:** Passed.
3. **HarderKdTreeTest:** Passed.
4. **EdgeCaseKDTreeTest:** Passed.
5. **NearestNeighborTest:** Passed.

Detailed Test Output:<a table of inputs and outputs for each of the tests>


/* *****************************************************************************
 *  List any other comments here. Feel free to provide any feedback   
 *  on  how helpful the class meeting was and on how much you learned 
 * from doing the assignment, and whether you enjoyed doing it.
 **************************************************************************** */
