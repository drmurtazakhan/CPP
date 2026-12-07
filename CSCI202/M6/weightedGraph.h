// File: weightedGraph.h
#ifndef H_weightedGraph
#define H_weightedGraph

#include <iostream>
#include <fstream>
#include <iomanip>
#include <cfloat>
#include <string>
#include "graphType.h"

using namespace std;

class weightedGraphType : public graphType
{
public:
    void createWeightedGraph();
    void shortestPath(int vertex);
    void printShortestDistance(int vertex);

    weightedGraphType(int size = 0);
    ~weightedGraphType();

protected:
    double **weights;
    double *smallestWeight;
};

void weightedGraphType::createWeightedGraph()
{
    ifstream infile;
    string fileName;

    if (gSize != 0)
        clearGraph();

    cout << "Enter input file name (e.g., graphFig20-7.txt) : ";
    cin >> fileName;
    cout << endl;

    infile.open(fileName);
    if (!infile)
    {
        cout << "Cannot open input file." << endl;
        return;
    }

    infile >> gSize;

    for (int i = 0; i < gSize; i++)
        for (int j = 0; j < gSize; j++)
            weights[i][j] = DBL_MAX;

    for (int index = 0; index < gSize; index++)
    {
        int vertex = 0;
        int adjacentVertex = 0;
        double weight = 0.0;

        infile >> vertex;
        infile >> adjacentVertex;

        while (adjacentVertex != -999)
        {
            infile >> weight;
            graph[vertex].insertLast(adjacentVertex);
            weights[vertex][adjacentVertex] = weight;
            infile >> adjacentVertex;
        }
    }

    infile.close();
}

void weightedGraphType::shortestPath(int vertex)
{
    for (int j = 0; j < gSize; j++)
        smallestWeight[j] = weights[vertex][j];

    bool *weightFound = new bool[gSize];

    for (int j = 0; j < gSize; j++)
        weightFound[j] = false;

    weightFound[vertex] = true;
    smallestWeight[vertex] = 0;

    for (int i = 0; i < gSize - 1; i++)
    {
        double minWeight = DBL_MAX;
        int v = vertex;

        for (int j = 0; j < gSize; j++)
        {
            if (!weightFound[j] && smallestWeight[j] < minWeight)
            {
                v = j;
                minWeight = smallestWeight[v];
            }
        }

        weightFound[v] = true;

        for (int j = 0; j < gSize; j++)
        {
            if (!weightFound[j] && minWeight < DBL_MAX && weights[v][j] < DBL_MAX)
            {
                if (minWeight + weights[v][j] < smallestWeight[j])
                    smallestWeight[j] = minWeight + weights[v][j];
            }
        }
    }

    delete [] weightFound;
}

void weightedGraphType::printShortestDistance(int vertex)
{
    cout << "Source Vertex: " << vertex << endl;
    cout << "Shortest Distance from Source to each Vertex." << endl;
    cout << "Vertex  Shortest_Distance" << endl;

    for (int j = 0; j < gSize; j++)
        cout << setw(4) << j << setw(12) << smallestWeight[j] << endl;

    cout << endl;
}

// constructor
weightedGraphType::weightedGraphType(int size)
    : graphType(size)
{
    weights = new double*[size];

    for (int i = 0; i < size; i++)
        weights[i] = new double[size];

    smallestWeight = new double[size];
}

weightedGraphType::~weightedGraphType()
{
    for (int i = 0; i < maxSize; i++)
        delete [] weights[i];

    delete [] weights;
    delete [] smallestWeight;
}

#endif