#ifndef ROADNETWORK_H
#define ROADNETWORK_H

#include <unordered_map>
#include <vector>
#include <utility>
#include <unordered_set>

class RoadNetwork
{
private:
    std::unordered_map<int, std::vector<std::pair<int, double>>> adjList;
    void dfsUtil(int node, std::unordered_set<int> &visited);

public:
    struct Path
    {
        double distance;
        std::vector<int> path;
        bool found;
    };
    // Map control functions
    void addEdge(int from, int to, double weight);
    void removeEdge(int from, int to);
    bool hasEdge(int from, int to) const;
    double getEdgeWeight(int from, int to) const;
    void updateEdgeWeight(int from, int to, double new_weight);

    // Query functions
    std::vector<int> getAllNodes() const;
    std::vector<int> getAllNeighbors(int node) const;
    int getNodeCount() const;
    int getEdgeCount() const;
    int getInDegree(int node) const;
    int getOutDegree(int node) const;

    // debugging
    void clear();
    void print() const;

    // Graph traversal and pathfinding
    void BFS(int startNode);                                     // BFS traversal
    void DFS(int startNode);                                     // DFS traversal using recursion
    Path shortestPathDijkstra(int startNode, int endNode) const; // Dijkstra shortest path
    bool isReachable(int start, int target) const;               // check reachability using DFS stack implementation
    std::vector<int> getConnectedNodes(int start) const;         // get all connected nodes using BFS
    Path shortestHopsPath(int startNode, int endNode) const;     // calculate shortest path in terms of hops(intersections to minimize turns or stops)

    // MST
    // Bellman-Ford
    // Topological Sort
};

#endif // ROADNETWORK_H