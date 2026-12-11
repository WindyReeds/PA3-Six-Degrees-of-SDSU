1. The [] trap. `indexOf` uses `count` and `at`. Say someone changed it to return index `[name]`.
   What would your program do when a user types a name that is not in the network? Be specific
   about what happens to index.

    If `name` does not already exist in the network, then it would try to add it.

2. Two shortest paths. Kai and Nia have two different shortest paths in the sample network.
   Which one does your program print? Explain why, using what you know about `addEdge` and
   BFS.

    //

3. BFS or DFS. Why does degrees of separation use BFS and not DFS? Describe a network
   where DFS would print a longer path.

    BFS traverses a graph by first visiting all nodes within 1 hop, then 2, etc. This helps us 
    find and keep track of the degrees of separation between two given nodes. DFS will print a longer 
    path whenever there are multiple routes to a node.

4. Big O. With `V` people and `E` friendships, what is the Big O of one call to `degreesOfSeparation`?
   Your load looks up two names in index for every FRIENDS line. With `P` people and `F` friend-
   ships, what is the Big O of load on average? What would it be if every name landed in the
   same bucket?

    One call to `degreesOfSeparation()` itself, not counting its call to `bfs()`, must traverse 
    backwards with `parent[]` to find the number of hops required to move between the given nodes.
    In the worst-case scenario where every node must be traversed, it runs in O(n) time, but typically 
    will run in O(log n) time.

5. Double pointers. `adj` is a `Node<int>**`. In PA2, choices was a `Scene<T>**`. What is
   the same about them, and what is different? Why is `adj` sized to capacity and not to the
   number of friendships?

    They are both used to build two-dimensional storage. `adj` is sized to capacity and not simply 
    the number of friendships because it should be able to hold a pointer to every other node if 
    necessary.

6. Your network. Describe your network in two or three sentences. Run all three questions
   on it. What did the program tell you that you did not expect?

    My network is made of two friend groups, one made up of more sci-fi-adjacent individuals and the 
    other of more fantastic individuals, with Jerry thrown in for good measure. 
    //