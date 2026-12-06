// compile: g++ -std=c++17 Test_shortestPath.cpp weightedGraph.h graphType.h unorderedLinkedList.h topologicalOrder.h -o Test_shortestPath.exe

// Run: ./Test_shortestPath.exe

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