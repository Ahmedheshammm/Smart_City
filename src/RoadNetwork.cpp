#include "RoadNetwork.h"
#include <unordered_map>
#include <vector>
#include <utility>
#include <queue>
#include <unordered_set>
#include <algorithm>
#include <stack>
#include <iostream>

void RoadNetwork::addEdge(int from, int to, double weight)
{
    adjList[from].emplace_back(to, weight);
}
void RoadNetwork::removeEdge(int from, int to)
{
    auto it = adjList.find(from);
    if (it == adjList.end())
        return;

    auto &neighbors = adjList[from];
    neighbors.erase(std::remove_if(neighbors.begin(), neighbors.end(),
                                   [to](const std::pair<int, double> &p)
                                   { return p.first == to; }),
                    neighbors.end());
}
bool RoadNetwork::hasEdge(int from, int to) const
{
    auto it = adjList.find(from);
    if (it == adjList.end())
        return false;
    for (const auto &[neighbor, weight] : it->second)
    {
        if (neighbor == to)
            return true;
    }
    return false;
}
double RoadNetwork::getEdgeWeight(int from, int to) const
{
    auto it = adjList.find(from);
    if (it == adjList.end())
        return -1.0;
    for (const auto &[neighbor, weight] : it->second)
    {
        if (neighbor == to)
            return weight;
    }
    return -1.0;
}

void RoadNetwork::updateEdgeWeight(int from, int to, double new_weight)
{
    auto it = adjList.find(from);
    if (it == adjList.end())
        return;
    for (auto &[neighbor, weight] : it->second)
    {
        if (neighbor == to)
        {
            weight = new_weight;
            return;
        }
    }
}

std::vector<int> RoadNetwork::getAllNodes() const
{
    std::vector<int> nodes;
    for (const auto &[node, neighbors] : adjList)
    {
        nodes.push_back(node);
    }
    return nodes;
}

std::vector<int> RoadNetwork::getAllNeighbors(int node) const
{
    std::vector<int> neighbors;
    auto it = adjList.find(node);
    if (it == adjList.end())
        return neighbors;
    for (const auto &[neighbor, weight] : it->second)
    {
        neighbors.push_back(neighbor);
    }
    return neighbors;
}
int RoadNetwork::getNodeCount() const
{
    return adjList.size();
}
int RoadNetwork::getEdgeCount() const
{
    int count = 0;
    for (const auto &[node, neighbors] : adjList)
    {
        count += neighbors.size();
    }
    return count;
}
int RoadNetwork::getInDegree(int node) const
{
    int degree = 0;
    for (const auto &[fromNode, neighbors] : adjList)
    {
        for (const auto &[neighbor, weight] : neighbors)
        {
            if (neighbor == node)
            {
                degree++;
            }
        }
    }
    return degree;
}
int RoadNetwork::getOutDegree(int node) const
{
    auto it = adjList.find(node);
    if (it == adjList.end())
        return 0;
    return it->second.size();
}

void RoadNetwork::clear()
{
    adjList.clear();
}
void RoadNetwork::print() const
{
    for (const auto &[node, neighbors] : adjList)
    {
        std::cout << "Node" << node << ":";
        for (const auto &[neighbor, weight] : neighbors)
        {
            std::cout << " -> (Node: " << neighbor << ", Weight: " << weight << ")";
        }
    }
}

void RoadNetwork::dfsUtil(int node, std::unordered_set<int> &visited)
{
    visited.insert(node);
    auto it = adjList.find(node);
    if (it == adjList.end())
    {
        return;
    }
    for (const auto &neighbor : it->second)
    {
        if (!visited.count(neighbor.first))
        {
            dfsUtil(neighbor.first, visited);
        }
    }
}

void RoadNetwork::DFS(int startNode) // DFS graph traversal using recursion
{
    if (adjList.find(startNode) == adjList.end())
    {
        return;
    }
    std::unordered_set<int> visited;
    dfsUtil(startNode, visited);
}

// use DFS to check reachability, i will implement this using a stack
bool RoadNetwork::isReachable(int start, int target) const
{
    if (start == target)
        return true;
    std::unordered_set<int> visited;
    std::stack<int> s;
    s.push(start);
    while (!s.empty())
    {
        auto current = s.top();
        s.pop();
        if (current == target)
            return true;
        if (visited.count(current))
            continue;

        visited.insert(current);
        auto it = adjList.find(current);
        if (it == adjList.end())
            continue;
        for (const auto &[neighbor, weight] : it->second)
        {
            if (!visited.count(neighbor))
            {
                s.push(neighbor);
            }
        }
    }
    return false;
}

// BFS traversal
void RoadNetwork::BFS(int startNode)
{
    std::unordered_set<int> visited;
    std::queue<int> q;
    visited.insert(startNode);
    q.push(startNode);
    while (!q.empty())
    {
        int current = q.front();
        q.pop();
        auto it = adjList.find(current);
        if (it == adjList.end())
        {
            continue;
        }
        for (const auto &[neighbor, weight] : it->second)
        {
            if (!visited.count(neighbor))
            {
                visited.insert(neighbor);
                q.push(neighbor);
            }
        }
    }
}
// get all connected nodes using BFS
std::vector<int> RoadNetwork::getConnectedNodes(int startNode) const
{
    std::vector<int> connectedNodes;
    std::unordered_set<int> visited;
    std::queue<int> q;
    visited.insert(startNode);
    connectedNodes.push_back(startNode);
    q.push(startNode);
    while (!q.empty())
    {
        int current = q.front();
        q.pop();

        auto it = adjList.find(current);
        if (it == adjList.end())
        {
            continue;
        }

        for (const auto &[neighbor, weight] : it->second)
        {
            if (!visited.count(neighbor))
            {
                visited.insert(neighbor);
                connectedNodes.push_back(neighbor);
                q.push(neighbor);
            }
        }
    }
    return connectedNodes;
}
// calculate shortest path in terms of hops(intersections to minimize turns or stops)
RoadNetwork::Path RoadNetwork::shortestHopsPath(int startNode, int endNode) const
{
    if (startNode == endNode)
    { // if start = end return 0 hops and vector holding only startNode
        return {0.0, {startNode}, true};
    }

    std::unordered_set<int> visited;
    std::queue<int> q;
    std::unordered_map<int, int> previousNodeTable;

    visited.insert(startNode);
    q.push(startNode);
    while (!q.empty())
    {
        auto current = q.front();
        q.pop();
        if (current == endNode)
        {
            break; // path found
        }
        auto it = adjList.find(current);
        if (it == adjList.end())
        {
            continue;
        }
        for (const auto &[neighbor, weight] : it->second)
        {
            if (!visited.count(neighbor))
            {
                visited.insert(neighbor);
                previousNodeTable[neighbor] = current;
                q.push(neighbor);
            }
        }
    }
    if (!visited.count(endNode))
    {
        return {0.0, {}, false}; // endNode not reachable from startNode
    }
    // backtrack to construct the path
    std::vector<int> path;
    int current = endNode;
    while (current != startNode)
    {
        path.push_back(current);
        current = previousNodeTable[current];
    }
    path.push_back(startNode);
    std::reverse(path.begin(), path.end());

    // calculate distance as number of hops
    double distance = static_cast<double>(path.size() - 1);

    return {distance, path, true};
}

// Dijkstra shortest path
RoadNetwork::Path RoadNetwork::shortestPathDijkstra(int startNode, int endNode) const
{
    std::unordered_map<int, double> distanceTable;
    std::unordered_set<int> visited;
    std::priority_queue<std::pair<double, int>, std::vector<std::pair<double, int>>, std::greater<>> pq;
    std::unordered_map<int, int> previousNodeTable;

    distanceTable[startNode] = 0.0;
    pq.push({0.0, startNode});
    while (!pq.empty())
    {
        auto [currentDistance, currentNode] = pq.top();
        pq.pop();
        if (visited.count(currentNode))
        { // check if node is already visited
            continue;
        }
        visited.insert(currentNode);
        if (currentNode == endNode)
        { // path is found
            break;
        }
        auto it = adjList.find(currentNode); // fetch neighbors from the graph
        if (it == adjList.end())
        {
            continue;
        }
        for (const auto &[neighbor, weight] : it->second)
        {
            double newDistance = currentDistance + weight;
            if (!distanceTable.count(neighbor) || newDistance < distanceTable[neighbor])
            { // update if there is no distance(not yet reached "inf") or found a smaller path
                distanceTable[neighbor] = newDistance;
                previousNodeTable[neighbor] = currentNode;
                pq.push({newDistance, neighbor});
            }
        }
    }
    if (!distanceTable.count(endNode))
    { // if end node is not reachable from start node
        return {0.0, {}, false};
    }
    // backtrack to construct the path
    std::vector<int> path;
    int current = endNode;
    while (current != startNode)
    {
        path.push_back(current);
        current = previousNodeTable[current];
    }
    path.push_back(startNode);
    std::reverse(path.begin(), path.end());

    return {distanceTable[endNode], path, true};
}