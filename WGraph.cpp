//Including awesome stuff
#include "WGraph.h"



//BEGIN CODE FROM SOURCE: CLASS NOTES
template <typename T>
Vertex<T>::Vertex(T n) { name = n; } // Assign 'name' during construction

template <typename T>
Vertex<T>::~Vertex() {} // No specific cleanup needed for Vertex



// CONSTRUCTOR
template <typename T>
WGraph<T>::WGraph(int sz) {
    m_size = sz;
    m_adj = new int*[m_size];
    m_conn = new int*[m_size]; // Allocate memory for m_conn
    for (int i = 0; i < m_size; ++i) {
        m_adj[i] = new int[m_size];
        m_conn[i] = new int[m_size];
        for (int j = 0; j < m_size; ++j) {
            m_adj[i][j] = std::numeric_limits<int>::max(); // std::numeric_limits<int>::max() indicates infinity/ no edge
            m_conn[i][j] = std::numeric_limits<int>::max(); // Initialize m_conn with infinity
        }
        m_conn[i][i] = 0; // Distance to self is 0
    }
    recalcFW = true; // Initially set to true
}

// DESTRUCTOR
template <typename T>
WGraph<T>::~WGraph() {
    for (int i = 0; i < m_size; ++i) {
        delete[] m_adj[i];
        delete[] m_conn[i];
    }
    delete[] m_adj;
    delete[] m_conn;
}

// Add a new vertex to the graph
template <typename T>
void WGraph<T>::addVertex(T name) {
    if (m_vertices.size() < m_size) {
        m_vertices.push_back(Vertex<T>(name));
        m_nameToIndex[name] = m_vertices.size() - 1;
    } else {
        std::cerr << "Graph capacity reached. Cannot add more vertices." << std::endl;
    }
}

// Add an edge with a weight between two vertices
template <typename T>
void WGraph<T>::addEdge(T name1, T name2, int weight) {
    if (m_nameToIndex.count(name1) > 0 && m_nameToIndex.count(name2) > 0) {
        int i = m_nameToIndex[name1];
        int j = m_nameToIndex[name2];
        m_adj[i][j] = weight;
        m_adj[j][i] = weight; // Symmetric for undirected graph
    } else {
        std::cerr << "One or both vertices not found in the graph." << std::endl;
    }
}

// Remove an edge between two vertices
template <typename T>
void WGraph<T>::removeEdge(T name1, T name2) {
    if (m_nameToIndex.count(name1) > 0 && m_nameToIndex.count(name2) > 0) {
        int i = m_nameToIndex[name1];
        int j = m_nameToIndex[name2];
        m_adj[i][j] = std::numeric_limits<int>::max();
        m_adj[j][i] = std::numeric_limits<int>::max();
    } else {
        std::cerr << "One or both vertices not found in the graph." << std::endl;
    }
}

// Check if two vertices are adjacent
template <typename T>
bool WGraph<T>::areAdjacent(T name1, T name2) {
    if (m_nameToIndex.count(name1) > 0 && m_nameToIndex.count(name2) > 0) {
        int i = m_nameToIndex[name1];
        int j = m_nameToIndex[name2];
        return m_adj[i][j] != std::numeric_limits<int>::max(); // True if weight is not infinity/ std::numeric_limits<int>::max()
    }
    return false;
}

// Get the weight of an edge
template <typename T>
int WGraph<T>::getWeight(T name1, T name2) {
    if (m_nameToIndex.count(name1) > 0 && m_nameToIndex.count(name2) > 0) {
        int i = m_nameToIndex[name1];
        int j = m_nameToIndex[name2];
        return m_adj[i][j];
    }
    return std::numeric_limits<int>::max(); // Return std::numeric_limits<int>::max() if no edge exists
}

// DFS traversal
template <typename T>
std::vector<T> WGraph<T>::dfs(T startVertex) {
    std::vector<T> visited_order;
    if (m_nameToIndex.count(startVertex) == 0) return visited_order;

    int startIndex = m_nameToIndex[startVertex];
    std::stack<int> stk;
    std::set<int> visited;

    stk.push(startIndex);
    while (!stk.empty()) {
        int current = stk.top();
        stk.pop();

        if (visited.count(current) != 0) continue;

        visited.insert(current);
        visited_order.push_back(m_vertices[current].name);

        for (int k = 0; k < m_size; ++k) {
            if (m_adj[current][k] != std::numeric_limits<int>::max() && visited.count(k) == 0) {
                stk.push(k);
            }
        }
    }
    return visited_order;
}

// BFS traversal
template <typename T>
std::vector<T> WGraph<T>::bfs(T startVertex) {
    std::vector<T> visited_order;
    if (m_nameToIndex.count(startVertex) == 0) return visited_order;

    int startIndex = m_nameToIndex[startVertex];
    std::queue<int> q;
    std::set<int> visited;

    q.push(startIndex);
    visited.insert(startIndex);

    while (!q.empty()) {
        int current = q.front();
        q.pop();

        visited_order.push_back(m_vertices[current].name);

        for (int k = 0; k < m_size; ++k) {
            if (m_adj[current][k] != std::numeric_limits<int>::max() && visited.count(k) == 0) {
                q.push(k);
                visited.insert(k);
            }
        }
    }
    return visited_order;
}
 

// Floyd-Warshall Algorithm
template <typename T>
void WGraph<T>::calcFW() {
    std::cout << "*** Calculating Floyd-Warshall *** " << std::endl;

    // Step 1: Initialize the connection matrix (m_conn) with the adjacency matrix (m_adj)
    // This step sets the initial shortest paths between directly connected nodes.
    for (int i = 0; i < m_size; ++i) {
        for (int j = 0; j < m_size; ++j) {
            // If there's an edge between i and j (indicated by m_adj[i][j] != std::numeric_limits<int>::max()),
            // copy the weight of the edge into m_conn.
            m_conn[i][j] = m_adj[i][j];
        }
        // The distance from a node to itself is always infinity, so we set m_conn[i][i] = std::numeric_limits<int>::max().
        m_conn[i][i] = std::numeric_limits<int>::max();
    }

    // Step 2: Apply the Floyd-Warshall algorithm to compute shortest paths
    // This triple nested loop iterates through all possible paths in the graph,
    // considering each node (im) as an intermediate point.

    for (int im = 0; im < m_size; ++im) { // Loop over all nodes as intermediate points
        for (int source = 0; source < m_size; ++source) { // Loop over all nodes as source points
            for (int sink = 0; sink < m_size; ++sink) { // Loop over all nodes as sink points
                // Step 2.1: Skip invalid cases
                // If either the source to intermediate (source -> im) or
                // intermediate to sink (im -> sink) path is unreachable,
                // then we skip the update for source -> sink.
                if (m_conn[source][im] == std::numeric_limits<int>::max() ||
                    m_conn[im][sink] == std::numeric_limits<int>::max()) {
                    continue; // No valid path exists through the intermediate node
                }

                // Step 2.2: Update shortest path using the intermediate node
                // If the path from source -> sink through im is shorter than the current
                // shortest path from source -> sink, update it.
                if (m_conn[source][sink] > m_conn[source][im] + m_conn[im][sink]) {
                    // Update the shortest path from source to sink
                    m_conn[source][sink] = m_conn[source][im] + m_conn[im][sink];
                }
            }
        }
    }

    // Step 3: Reset the flag to indicate that Floyd-Warshall results are up-to-date
    recalcFW = false;
}

// Find the cheapest path
template <typename T>
double WGraph<T>::cheapestCost(T i, T j) {
    if (m_nameToIndex.count(i) == 0 || m_nameToIndex.count(j) == 0) {
        throw std::invalid_argument("One or both vertices not found in the graph.");
    }

    int source = m_nameToIndex[i];
    int sink = m_nameToIndex[j];

    if (recalcFW) {
        calcFW();
    }

    return m_conn[source][sink];
}
//END OF COODE FROM SOURCE: CLASS NOTES

//Function which calculates and displays the Minimum Spanning Tree of the Graph
template <typename T>
void WGraph<T>::computeMST(){
    std::unordered_multimap<int, std::array<int, 2>> map; //https://www.geeksforgeeks.org/cpp/unordered_multimap-and-its-application/ and Gemini for std::array when solving an error happening when using int* instead where once one value was updated, all values would be updated
    std::priority_queue<int, std::vector<int>, std::greater<int>> q; //https://www.geeksforgeeks.org/cpp/priority-queue-in-cpp-stl/

    //Getting the edges and putting them into a priority queue
    for (int i = 0; i < m_size; i++){
        for (int j = i + 1; j < m_size; j++){ //Undirected graph so only need to input edges from one half of the adjacency matrix (I chose the top right half)
            if (m_adj[i][j] != std::numeric_limits<int>::max()){
                q.push(m_adj[i][j]);
                map.insert({m_adj[i][j], {i, j}}); //Inserting edge's nodes into a map with the weight as the key
            }
        }
    }

    std::vector<std::array<int, 3>> mstEdges;
    std::vector<std::set<int>> visitedIslands;
    int cost = 0;

    //Going through all the edges and deciding whether they should be added to the MST
    while (!q.empty()){
        //Getting the edge values and removing them from the queue and map
        int key = q.top();
        q.pop();
        std::array<int, 2> value = map.find(key)->second;
        map.erase(map.find(key));

        //Seeing if the vertices have already been visited. Sets index of island its on if it has, otherwise sets index to -1
        int vertex1SetIndex = -1;
        int vertex2SetIndex = -1;
        for (int i = 0; i < visitedIslands.size(); i++) if (visitedIslands[i].count(value[0]) != 0){
            vertex1SetIndex = i;
            break;
        }
        for (int i = 0; i < visitedIslands.size(); i++) if (visitedIslands[i].count(value[1]) != 0){
            vertex2SetIndex = i;
            break;
        }

        if (vertex1SetIndex != -1 && vertex2SetIndex != -1){ //If both vertices are already in the MST
            if (vertex1SetIndex == vertex2SetIndex) continue; //If both are on the same island, a shorter path has already been determined
            //If vertices are on different islands, combine the islands by adding the edge
            mstEdges.push_back({key, value[0], value[1]});
            cost += key;

            if (vertex1SetIndex < vertex2SetIndex){
                for (int i : visitedIslands[vertex2SetIndex]) visitedIslands[vertex1SetIndex].insert(i);
                visitedIslands.erase(visitedIslands.begin() + vertex2SetIndex); //Adapted from: https://en.cppreference.com/cpp/container/vector/erase
            }
            if (vertex1SetIndex > vertex2SetIndex){
                for (int i : visitedIslands[vertex1SetIndex]) visitedIslands[vertex2SetIndex].insert(i);
                visitedIslands.erase(visitedIslands.begin() + vertex1SetIndex); //Adapted from: https://en.cppreference.com/cpp/container/vector/erase
            }
        }
        else if (vertex1SetIndex == -1 && vertex2SetIndex == -1){ //If neither of the vertices are already in the MST
            mstEdges.push_back({key, value[0], value[1]});
            cost += key;
            std::set<int> newIsland = {value[0], value[1]};
            visitedIslands.push_back(newIsland);
        }
        else{ //If only one of the vertices are already in the MST
            mstEdges.push_back({key, value[0], value[1]});
            cost += key;
            if (vertex1SetIndex != -1) visitedIslands[vertex1SetIndex].insert(value[1]);
            if (vertex2SetIndex != -1) visitedIslands[vertex2SetIndex].insert(value[0]);
        }
    }

    int mstMatrix[m_size][m_size] = {}; //Initializes 2D matrix with values of 0
    //Updating matrix values for each edge in the MST
    for (std::array<int, 3> edge : mstEdges){
        mstMatrix[edge[1]][edge[2]] = edge[0];
        mstMatrix[edge[2]][edge[1]] = edge[0];
    }

    //Outputting MST and its cost
    std::cout << "The MST Cost is: " << cost << std::endl;
    for (int i = 0; i < m_size; i++){
        for (int j = 0; j < m_size; j++) std::cout << mstMatrix[i][j] << " ";
        std::cout << std::endl;
    }
}

//BEGIN CODE FROM GEMINI: PROMPTED WITH main.cpp FILE WITH ERROR MESSAGE WHEN TRYING TO COMPILE PROGRAM AFTER ADDING WGraph<double>* graph = new WGraph<double>(numNodes);
template class WGraph<int>; //Line added so program could run while keeping WGraph.h and WGraph.cpp separate files
//END OF CODE FROM GEMINI