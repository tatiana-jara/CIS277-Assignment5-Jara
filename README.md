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

The program uses C++23.

Compile the campus demonstration from the repository root:

```bash
g++ -std=c++23 -Wall -Wextra -pedantic main.cpp GraphSearch.cpp -o campus_search
```

Compile the independent student tests:

```bash
g++ -std=c++23 -Wall -Wextra -pedantic -I. tests/student_tests.cpp GraphSearch.cpp -o student_tests
```

The campus demonstration and student tests must be compiled separately because each contains its own `main()` function.

## How to Run

Run the campus demonstration:

```bash
./campus_search
```

Run the independent student tests:

```bash
./student_tests
```

For Windows PowerShell:

```powershell
.\campus_search.exe
.\student_tests.exe
```

Run the official Assignment 5 Validator:

```bash
python validate.py
```

## Tests and Results

### Campus Demonstration

The four required campus cases were compiled and executed in OnlineGDB using C++23.

| Input / Test Case | Expected BFS | Actual BFS | Expected DFS | Actual DFS | Status |
|---|---|---|---|---|---|
| Original campus, A to F | A → C → E → F | A → C → E → F | A, B, D, E, C, F | A, B, D, E, C, F | PASS |
| C-E closed, A to F | A → B → D → E → F | A → B → D → E → F | A, B, D, E, F, C | A, B, D, E, F, C | PASS |
| E-F closed in original campus, A to F | Empty path | Empty path | A, B, D, E, C | A, B, D, E, C | PASS |
| Original campus, A to A | A | A | A, B, D, E, C, F | A, B, D, E, C, F | PASS |

All four cases matched the expected results.

Program exit code: 0.

### Independent Student Tests

The `tests/student_tests.cpp` file contains 20 independent checks:

- 8 checks for BFS and DFS in the four required campus cases, documented in the Campus Demonstration table above.
- 12 additional checks covering graph construction, changed inputs, isolated vertices, empty graph construction, and graph preservation, documented in the table below.

#### Changed Input Cases

In addition to the required campus cases, I tested different starting vertices, destinations, and a custom graph.

The custom graph contains five vertices with the following input edges:

```text
{2, 0}, {1, 0}, {0, 2}, {0, 1}, {2, 3}, {3, 2}
```

Expected adjacency list:

```text
0: [1, 2]
1: [0]
2: [0, 3]
3: [2]
4: []
```

| Test / Input | Expected Result | Actual Result | Status |
|---|---|---|---|
| Original adjacency list | Campus adjacency list | Matches expected | PASS |
| BFS from F to A | F, E, C, A | F, E, C, A | PASS |
| DFS from F | F, E, C, A, B, D | F, E, C, A, B, D | PASS |
| Custom graph construction | Sorted and unique neighbors, isolated vertex retained | Matches expected | PASS |
| Custom BFS from 1 to 3 | [1, 0, 2, 3] | [1, 0, 2, 3] | PASS |
| Custom DFS from 1 | [1, 0, 2, 3] | [1, 0, 2, 3] | PASS |
| BFS from 0 to isolated vertex 4 | Empty vector | Empty vector | PASS |
| DFS from isolated vertex 4 | [4] | [4] | PASS |
| BFS from 4 to 4 | [4] | [4] | PASS |
| Empty graph construction | Empty graph | Empty graph | PASS |
| Original graph after searches | Unchanged graph | Unchanged graph | PASS |
| Custom graph after searches | Unchanged graph | Unchanged graph | PASS |

The eight BFS and DFS checks for the four required campus cases are covered in the Campus Demonstration table above.

**Student test results: 20/20 PASS**

Program exit code: 0.

### Official Assignment 5 Validator

The instructor-provided Assignment 5 Validator was executed separately from the independent student tests.

The following official files were used:

- `validate.py`
- `tests/public_tests.cpp`
- `.github/workflows/validate.yml`

**Local execution command:**

```powershell
python validate.py
```

**Actual validator results:**

```text
PASS campus adjacency lists
PASS BFS campus path
PASS DFS campus visit order
PASS BFS detour
PASS DFS detour
PASS sort, deduplicate, and retain isolated vertices
PASS unreachable goal
PASS start equals goal
PASS DFS from isolated vertex
PASS changed start and goal
PASS empty graph construction
```

The official validator was executed in both GitHub Actions and Windows PowerShell.

| Environment | Passed | Failed | Status |
|---|---|---|---|
| GitHub Actions | 11/11 | 0 | PASS |
| Windows PowerShell | 11/11 | 0 | PASS |

Local exit code: 0.

Validation date: November 30, 2026.

The GitHub Actions workflow completed successfully. A Node.js deprecation warning appeared in the instructor-provided workflow, but it did not affect the validation results.

The instructor-provided validator files were kept unchanged.

### Development and Testing Environment

- Programming language: C++23
- Online development environment: OnlineGDB
- Local compiler: GCC 16.2.0
- Python version: 3.13.14
- Compiler environment: MSYS2 UCRT64
- Local terminal: Windows PowerShell
- Version control: GitHub
- Automated validation: GitHub Actions

### Final Test Summary

| Test Category | Result | Status |
|---|---|---|
| Required campus demonstrations | 4/4 | PASS |
| Independent student tests | 20/20 | PASS |
| Official validator - GitHub Actions | 11/11 | PASS |
| Official validator - Windows PowerShell | 11/11 | PASS |

All executed tests passed successfully.

The original BFS and DFS predictions matched the actual program results.

## Analysis Questions

### 1. Why does C remain ahead of D after BFS processes B? How does this affect the parent of E?

BFS uses a FIFO (First-In, First-Out) queue. After processing A, the queue contains B and C. When B is processed, D is discovered and added to the back of the queue. The queue becomes:

```text
[C, D]
```

C remains ahead of D because it was added to the queue earlier.

When C is processed, it discovers E, marks E as visited, and records C as its parent.

```text
parent[E] = C
```

When D later checks E, E has already been marked as visited. Therefore, D does not change its parent or add it to the queue again. This allows BFS to reconstruct the shortest path:

```text
A -> C -> E -> F
```

The path contains three walkways.

### 2. What does the DFS call for C do when it finds both neighbors marked? Which call resumes on the original map?

On the original campus map, the active recursive calls when C is entered are:

```text
[A, B, D, E, C]
```

C checks its two neighbors, A and E. Since both have already been visited, C does not make any additional recursive calls. The function for C finishes and returns to E because E was the function that called C directly. The active calls become:

```text
[A, B, D, E]
```

E resumes its neighbor loop, skips D because it is already visited, and then discovers F. A remains paused until the entire recursive call for B finishes. This demonstrates how DFS uses the call stack and backtracking to explore one branch before continuing with another.

### 3. Give the time and auxiliary space bounds for your BFS and DFS, using V for vertices and E for edges. Account for visited state, the queue or recursive stack, and the returned vector.

#### Breadth-First Search (BFS)

**Time Complexity: O(V + E)**

BFS initializes the visited and parent vectors, which takes O(V) time. Each vertex is marked when it enters the queue, so each vertex is enqueued and processed at most once. This takes O(V) time. The algorithm examines the adjacency lists of the processed vertices. In an undirected graph, each edge appears in two adjacency lists, so examining all edges takes O(E) time. Reconstructing and reversing the shortest path takes O(V) time in the worst case. Therefore, the total worst-case time complexity is O(V + E).

**Auxiliary Space Complexity: O(V)**

The visited vector uses O(V) space. The parent vector uses O(V) space. The queue can contain up to V vertices in the worst case, so it uses O(V) space. The returned route can also contain up to V vertices, requiring O(V) output space. The total auxiliary space is O(V), and the combined auxiliary and output space remains O(V).

#### Depth-First Search (DFS)

**Time Complexity: O(V + E)**

DFS initializes the visited vector, which takes O(V) time. Each reachable vertex is visited at most once, and the algorithm examines its adjacency list. In the worst case, all vertices are reachable and all edges are examined. Therefore, the total worst-case time complexity is O(V + E).

**Auxiliary Space Complexity: O(V)**

The visited vector uses O(V) space. The recursive call stack can contain up to V active calls in the worst case, requiring O(V) space. The returned visit-order vector can contain up to V vertices, requiring O(V) output space. The total auxiliary space is O(V), and the combined auxiliary and output space remains O(V).

#### Complexity Summary

| Algorithm | Time Complexity | Auxiliary Space | Output Space |
|---|---|---|---|
| BFS | O(V + E) | O(V) | O(V) |
| DFS | O(V + E) | O(V) | O(V) |

These bounds describe the search algorithms using an already constructed adjacency list. The separate cost of constructing and sorting the graph is not included. 

The input graph itself requires O(V + E) space.

## AI Use

During implementation, ChatGPT helped me adapt my previous BFS In-Class Assignment to the required function interfaces, develop the graph construction and recursive DFS code, and prepare independent student tests.

I reused the BFS logic that I completed in the In-Class Assignment, including marking vertices before enqueueing them and recording the parent of each newly discovered vertex.

I also reused the instructor-provided route reconstruction helper and followed the recursive DFS approach presented in the instructor's lecture.

One specific design choice was to use `std::sort()` followed by `std::unique()` and `erase()` when constructing the adjacency list. I kept this approach because it ensures that neighbors are stored in ascending order without duplicates.

I checked this design choice using the custom five-vertex graph containing unsorted and reversed edges, duplicate walkways, and an isolated vertex. The graph construction test passed.

Another important design choice was to use fresh visited state for every BFS and DFS call. I verified the search functions using different starting vertices, destinations, graph structures, and isolated vertices.

I compiled and executed the four campus demonstration cases in OnlineGDB and compared the actual results with the predictions from my initial plan.

I also executed the 20 independent student tests and the official Assignment 5 Validator. All tests passed.

When PowerShell did not initially recognize the C++ compiler, I used ChatGPT to help me install GCC through MSYS2 and configure the environment. After completing the configuration, I successfully ran the official validator locally.

Through this assignment, I learned that BFS explores vertices by distance and uses parent records to reconstruct the shortest path, while DFS explores one branch at a time and uses the recursive call stack to return to previous function calls.

I also learned that the DFS visit order does not necessarily represent a continuous route or the shortest path.

ChatGPT assisted with planning, implementation, test development, troubleshooting, and documentation. I verified the program by compiling it, executing the test cases, comparing the expected and actual results, and running the instructor-provided validator in both GitHub Actions and Windows PowerShell.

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

