// File: testProgGraph.cpp
// Compile: g++ -std=c++17 testProgGraph.cpp weightedGraph.h graphType.h unorderedLinkedList.h topologicalOrder.h -o testProgGraph.exe

// Run: ./testProgGraph.exe

#include <iostream>
#include "weightedGraph.h"
#include "topologicalOrder.h"

using namespace std;

int main()
{
    weightedGraphType wGraph(10);
    int sourceVertex = 0;

    // Prompts for input file name (enter: graphFig20-7.txt)
    wGraph.createWeightedGraph();
    cout << "Enter source vertex for shortest path: ";
    cin >> sourceVertex;
    cout << endl;

    wGraph.shortestPath(sourceVertex);
    wGraph.printShortestDistance(sourceVertex);

    return 0;
}