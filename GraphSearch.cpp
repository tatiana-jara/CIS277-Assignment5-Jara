#include "GraphSearch.h"
#include <algorithm>
#include <queue>

Graph buildGraph(std::size_t vertexCount, const std::vector<Edge>& edges)
{
    Graph graph(vertexCount);

    for (const Edge& edge : edges)
    {
        Vertex u = edge.first;
        Vertex v = edge.second;

        graph[u].push_back(v);
        graph[v].push_back(u);
    }

    for (auto& neighbors : graph)
    {
        std::sort(neighbors.begin(), neighbors.end());

        neighbors.erase(
            std::unique(neighbors.begin(), neighbors.end()),
            neighbors.end());
    }

    return graph;
}

static std::vector<Vertex> rebuildRoute(
    const std::vector<Vertex>& parent,
    Vertex start, Vertex goal)
{
    std::vector<Vertex> route;

    for (Vertex current = goal;
         current != start;
         current = parent[current])
    {
        route.push_back(current);
    }

    route.push_back(start);
    std::reverse(route.begin(), route.end());

    return route;
}

std::vector<Vertex> shortestPathBFS(
    const Graph& graph, Vertex start, Vertex goal)
{
    std::queue<Vertex> pending;
    std::vector<bool> seen(graph.size(), false);
    std::vector<Vertex> parent(graph.size(), graph.size());

    parent[start] = start;

    seen[start] = true;
    pending.push(start);

    while (!pending.empty())
    {
        const Vertex current = pending.front();
        pending.pop();

        if (current == goal)
        {
            return rebuildRoute(parent, start, goal);
        }

        for (Vertex next : graph[current])
        {
            if (seen[next])
                continue;

            seen[next] = true;
            parent[next] = current;
            pending.push(next);
        }
    }

    return {};
}

static void dfsVisit(
    const Graph& graph,
    Vertex current,
    std::vector<bool>& seen,
    std::vector<Vertex>& order)
{
    seen[current] = true;
    order.push_back(current);

    for (Vertex next : graph[current])
    {
        if (!seen[next])
        {
            dfsVisit(graph, next, seen, order);
        }
    }
}

std::vector<Vertex> depthFirstOrder(
    const Graph& graph, Vertex start)
{
    std::vector<bool> seen(graph.size(), false);
    std::vector<Vertex> order;

    dfsVisit(graph, start, seen, order);

    return order;
}