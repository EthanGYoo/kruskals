//ALL CODE BELOW TAKEN FROM CLASS NOTES EXCEPT computeMST() FUNCTION
#include <iostream>
#include <vector>
#include <stack>
#include <queue>
#include <set>
#include <unordered_map>
#include <limits> // For numeric limits to indicate infinity for conn matrix



// CLASS TO REPRESENT EACH VERTEX
template <typename T>
class Vertex {
public:
    T name; // Each vertex has a 'name' of type T
    Vertex(T n); // Constructor
    ~Vertex(); // Destructor
};



// CLASS TO REPRESENT A WEIGHTED GRAPH
template <typename T>
class WGraph {
public:
    WGraph(int sz); // Constructor to initialize graph of a given size
    ~WGraph(); // Destructor to clean up dynamic allocations

    void addVertex(T name);
    void addEdge(T name1, T name2, int weight);
    void removeEdge(T name1, T name2);
    bool areAdjacent(T name1, T name2);
    int getWeight(T name1, T name2);
    std::vector<T> dfs(T startVertex);
    std::vector<T> bfs(T startVertex);
    int findIslands();
    double cheapestCost(T i, T j); // Find the cheapest path between two vertices, uses calcFW()
    void calcFW(); // Calculate the Floyd-Warshall algorithm to find shortest paths
    void computeMST(); //Calculate and display the Minimum Spanning Tree of the Graph

private:
    int m_size; // Maximum number of vertices in the graph
    int** m_adj; // 2D array representing adjacency matrix for edge weights
    std::vector<Vertex<T>> m_vertices; // List of vertices
    std::unordered_map<T, int> m_nameToIndex; // Map to track each vertex's index by name

    // FW code
    bool recalcFW;               // Flag to determine if Floyd-Warshall needs recalculation
    int** m_conn;                // Matrix to store shortest paths between all pairs of vertices
};