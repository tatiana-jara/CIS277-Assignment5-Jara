# Assignment 5: Campus Graph Search with BFS and DFS

## Student

Tatiana Jara

## Design

### Initial Plan

The purpose of this assignment is to create a campus graph and explore it using Breadth-First Search (BFS) and Depth-First Search (DFS).

**Graph Construction**

I plan to use a vector of vectors to represent the adjacency list. Each building will have its own row, including isolated buildings. Since the walkways are two-way, each edge will be added to both vertices' neighbor lists. I will sort each list in ascending order and remove duplicate neighbors.

**Breadth-First Search (BFS)**

I plan to use a FIFO queue to store the vertex IDs that need to be processed. I will mark each vertex as visited when it enters the queue to avoid visiting it more than once.

When a new vertex is discovered, I will save the current vertex as its parent. Once the goal is reached, I will follow the parent links backward and reverse the result to obtain the shortest path in travel order.

If the goal is unreachable, the function will return an empty vector. If the start and goal are the same, it will return a vector containing only that vertex.

**Depth-First Search (DFS)**

I plan to use a recursive helper function and a visited vector. Each vertex will be marked as visited and added to the order vector when its function call begins.

The function will explore unvisited neighbors in ascending order. When a vertex has no unvisited neighbors, its function call will finish and return to the function that called it. The previous function will then continue checking its remaining neighbors.

### Reuse of BFS In-Class Assignment

For this assignment, I plan to adapt my previous BFS In-Class Assignment, which I completed using OnlineGDB.

In that exercise, the instructor provided the campus graph builder, the route reconstruction helper, and the test driver.

I completed the three TODOs in the `shortestRoute()` function:

1. Marking the starting vertex as visited and adding it to the queue.
2. Calling `rebuildRoute()` when the destination is reached.
3. Exploring unseen neighbors, marking them as visited, recording their parents, and adding them to the queue.

For Assignment 5, I plan to reuse this BFS logic and the route reconstruction helper provided by the instructor.

I will rename `shortestRoute()` to `shortestPathBFS()` to match the required interface.

I will replace the campus-specific `buildCampus()` function with a general `buildGraph()` function that accepts a vertex count and a vector of edges.

The new graph builder will sort neighbors, remove duplicates, and support isolated vertices.

I will also implement recursive DFS based on the instructor's DFS lecture and create independent tests for the required functions.

### Campus Graph

```text
       A
      / \
     B   C
     |   |
     D---E---F
```

The campus graph contains six vertices and six undirected edges.

| Building | Vertex ID | Neighbors |
|---|---|---|
| A | 0 | B, C |
| B | 1 | A, D |
| C | 2 | A, E |
| D | 3 | B, E |
| E | 4 | C, D, F |
| F | 5 | E |

### Predictions Before Implementation

**Predicted BFS shortest path:**

A → C → E → F

Number of walkways: 3

**Predicted BFS Queue Trace**

| Action | Queue |
|---|---|
| Initialize | [A] |
| After processing A | [B, C] |
| After processing B | [C, D] |
| After processing C | [D, E] |

C remains ahead of D because BFS uses a FIFO queue. Therefore, C discovers E before D can discover it, and C becomes the parent of E.

**Predicted DFS Visit Order:**

A, B, D, E, C, F

The first recursive call that finishes is C because both of its neighbors, A and E, have already been visited.

Active calls before C returns:

[A, B, D, E, C]

Active calls after C returns:

[A, B, D, E]

The call for E resumes because E called C directly.

These predictions are made before implementing and running the program.

## How to Compile

To be completed after implementation.

## How to Run

To be completed after implementation.

## Tests and Results

Pending implementation and testing.

### Assignment 5 Validator

The official validator is currently unavailable because Canvas indicates that the folder containing the ZIP file is locked.

The validator results will be recorded once access is available and the tests have been executed.

## Analysis Questions

To be completed after implementation.

## AI Use

