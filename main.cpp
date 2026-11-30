#include "GraphSearch.h"
#include <iostream>
#include <string_view>

constexpr std::string_view labels = "ABCDEF";

constexpr Vertex A = 0, B = 1, C = 2,
                 D = 3, E = 4, F = 5;

void printVertices(const std::vector<Vertex>& vertices,
                   std::string_view separator)
{
    for (std::size_t i = 0; i < vertices.size(); ++i)
    {
        if (i > 0)
            std::cout << separator;

        std::cout << labels[vertices[i]];
    }
}

void runCase(std::string_view name, const Graph& graph,
             Vertex start, Vertex goal)
{
    std::cout << name << "\n";

    const auto path = shortestPathBFS(graph, start, goal);
    const auto order = depthFirstOrder(graph, start);

    std::cout << "BFS path: ";

    if (path.empty())
    {
        std::cout << "No route";
    }
    else
    {
        printVertices(path, " -> ");

        const auto walkways = path.size() - 1;
        std::cout << " (" << walkways << " walkways)";
    }

    std::cout << "\nDFS order: ";
    printVertices(order, ", ");

    std::cout << "\n\n";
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

    runCase("Case 1: Original campus, A to F",
            original, A, F);

    runCase("Case 2: C-E closed, A to F",
            closedCE, A, F);

    runCase("Case 3: E-F closed, A to F",
            closedEF, A, F);

    runCase("Case 4: Original campus, A to A",
            original, A, A);

    return 0;
}