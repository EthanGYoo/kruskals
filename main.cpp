//Including awesome stuff
#include "WGraph.h"
#include <fstream>
#include <string>
#include <sstream>

//main function where program is run
int main(int argc, char** argv){
    //Checking if there are the correct amount of command line arguments
    if (argc != 2){
        std::cout << "Error: Invalid number of arguments" << std::endl;
        return -1;
    }

    //Initializing file streams and input
    std::ifstream inf;
    char* input = argv[1];
    
    //Testing if files can be openned properly, cancels the function call if not
    try{
        inf.open(input);
        if (!inf.is_open()) throw -1;
    }
    catch (int e){
        if (e == -1) std::cout << "Unable to open input file" << std::endl;
        if (inf.is_open()) inf.close();
        return -1;
    }

    std::string line;

    //Getting number of nodes and initializing the graph
    std::getline(inf, line);
    int numNodes = std::stoi(line);
    WGraph<int>* graph = new WGraph<int>(numNodes);

    //Adding the vertexes to the graph
    for (int i = 0; i < numNodes; i++) graph->addVertex(i);

    //Adding edges to the graph
    for (int i = 0; i < numNodes; i++){
        //Getting the line and putting it into a stringstream
        std::getline(inf, line);
        std::stringstream stream;
        stream << line;

        //Inputting all the edges and weights in the line
        for (int j = 0; j < numNodes; j++){
            std::string stringValue;
            std::getline(stream, stringValue, ' ');
            if (j <= i) continue; //Undirected graph so only need to input edges from one half of the adjacency matrix (I chose the top right half)
            int weight = std::stoi(stringValue);
            if (weight != 0) graph->addEdge(i, j, weight); //Only adding and edge if there's weight
        }
    }

    //Checking if end of file has been reached. If not, throws an error
    std::getline(inf, line);
    if (line != "END"){
        std::cout << "Error: Invalid adjacency matrix" << std::endl;
        if (inf.is_open()) inf.close();
        return -1;
    }

    graph->computeMST();

    if (inf.is_open()) inf.close();
    delete graph;
}