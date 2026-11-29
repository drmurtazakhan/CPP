// File: testProgGraph.cpp
#include <iostream>
#include "weightedGraph.h"
#include "topologicalOrder.h"

using namespace std;

int main()
{
    weightedGraphType wGraph(10);
    int sourceVertex = 0;

    wGraph.createWeightedGraph();
    cout << "Enter source vertex for shortest path: ";
    cin >> sourceVertex;
    cout << endl;

    wGraph.shortestPath(sourceVertex);
    wGraph.printShortestDistance(sourceVertex);

    return 0;
}