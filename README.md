# Kruskal’s
For this assignment, I implemented the computeMST() function for the WGraph class (taken from class notes). The function utilizes Kruskal's algorithm to compute the minimum spanning tree, for my implementation I utilized a priority queue and an unordered multimap to keep track of the edges and their values. The minimum spanning tree is outputted and displayed in the terminal.

## Sample Input File
7\
0.0 1.0 0.0 1.0 8.0 10.0 0.0\
1.0 0.0 1.0 0.0 0.0 10.0 0.0\
0.0 1.0 0.0 0.0 1.0 0.0 0.0\
1.0 0.0 0.0 0.0 5.0 5.0 0.0\
8.0 0.0 1.0 5.0 0.0 2.0 2.0\
10.0 10.0 0.0 5.0 2.0 0.0 0.0\
0.0 0.0 0.0 0.0 2.0 0.0 0.0\
END

## Source Files 

* main.cpp
* WGraph.cpp
* WGraph.h

## References

* Ethan Yoo
* Class Resources
* Google Gemini (Mainly used for debugging)
* https://www.geeksforgeeks.org/cpp/unordered_multimap-and-its-application/
* https://www.geeksforgeeks.org/cpp/priority-queue-in-cpp-stl/
* https://en.cppreference.com/cpp/container/vector/erase

## Known Errors

* None that I know of

## Build Insructions

* g++ *.cpp -o main.exe

## Execution Instructions

* ./main.exe [input file]