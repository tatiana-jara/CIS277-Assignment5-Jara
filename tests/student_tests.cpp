#include "GraphSearch.h"
#include <iostream>
#include <string_view>

constexpr Vertex A = 0, B = 1, C = 2,
                 D = 3, E = 4, F = 5;

int failures = 0;
int totalTests = 0;

// Compare actual and expected results.
void check(std::string_view name, bool passed)
{
    ++totalTests;

    std::cout << name
              << (passed ? " [PASS]" : " [FAIL]")
              << '\n';

    if (!passed)
        ++failures;
}

int main()
{
    const Graph original = buildGraph(6, 
    {
        {A, B}, {A, C}, {B, D},
        {C, E}, {D, E}, {E, F}
    });

    const Graph closedCE = buildGraph(6, 
    {
        {A, B}, {A, C}, {B, D},
        {D, E}, {E, F}
    });

    const Graph closedEF = buildGraph(6,  
    {
        {A, B}, {A, C}, {B, D},
        {C, E}, {D, E}
    });

    // Test 1: Graph construction.
    const Graph expectedGraph = 
    {
        {B, C},
        {A, D},
        {A, E},
        {B, E},
        {C, D, F},
        {E}
    };

    check("Original adjacency list",
          original == expectedGraph);

    // Test 2: Original campus.
    check("Original campus - BFS",
          shortestPathBFS(original, A, F) ==
          std::vector<Vertex>{A, C, E, F});

    check("Original campus - DFS",
          depthFirstOrder(original, A) ==
          std::vector<Vertex>{A, B, D, E, C, F});

    // Test 3: Close C-E.
    check("C-E closed - BFS",
          shortestPathBFS(closedCE, A, F) ==
          std::vector<Vertex>{A, B, D, E, F});

    check("C-E closed - DFS",
          depthFirstOrder(closedCE, A) ==
          std::vector<Vertex>{A, B, D, E, F, C});

    // Test 4: Close E-F in the original campus.
    check("E-F closed - BFS",
          shortestPathBFS(closedEF, A, F).empty());

    check("E-F closed - DFS",
          depthFirstOrder(closedEF, A) ==
          std::vector<Vertex>{A, B, D, E, C});

    // Test 5: Start equals goal.
    check("Start equals goal - BFS",
          shortestPathBFS(original, A, A) ==
          std::vector<Vertex>{A});

    check("Start equals goal - DFS",
          depthFirstOrder(original, A) ==
          std::vector<Vertex>{A, B, D, E, C, F});

    // Test 6: Changed endpoints.
    check("Changed endpoints - BFS",
          shortestPathBFS(original, F, A) ==
          std::vector<Vertex>{F, E, C, A});

    check("Changed starting vertex - DFS",
          depthFirstOrder(original, F) ==
          std::vector<Vertex>{F, E, C, A, B, D});

    // Test 7: Changed graph with duplicate and reversed edges.
    const Graph customGraph = buildGraph(5, 
    {
        {2, 0}, {1, 0}, {0, 2},
        {0, 1}, {2, 3}, {3, 2}
    });

    const Graph expectedCustom = 
    {
        {1, 2},
        {0},
        {0, 3},
        {2},
        {}
    };

    check("Sorted neighbors, duplicates and reversed edges",
          customGraph == expectedCustom);

    check("Changed graph - BFS",
          shortestPathBFS(customGraph, 1, 3) ==
          std::vector<Vertex>{1, 0, 2, 3});

    check("Changed graph - DFS",
          depthFirstOrder(customGraph, 1) ==
          std::vector<Vertex>{1, 0, 2, 3});

    // Test 8: Isolated vertex.
    check("Isolated destination - BFS",
          shortestPathBFS(customGraph, 0, 4).empty());

    check("Isolated starting vertex - DFS",
          depthFirstOrder(customGraph, 4) ==
          std::vector<Vertex>{4});

    check("Isolated start equals goal - BFS",
          shortestPathBFS(customGraph, 4, 4) ==
          std::vector<Vertex>{4});

    // Test 9: Empty graph construction.
    check("Empty graph construction",
          buildGraph(0, {}).empty());

    // Test 10: Verify that searches preserve the graph.
    check("Original graph unchanged",
          original == expectedGraph);

    check("Custom graph unchanged",
          customGraph == expectedCustom);

    // Print the test summary.
    std::cout << "\nTests passed: "
              << totalTests - failures
              << " / " << totalTests << '\n';

    return failures == 0 ? 0 : 1;
}
