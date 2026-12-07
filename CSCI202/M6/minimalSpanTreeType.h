// File: minimalSpanTreeType.h
#ifndef H_msTree
#define H_msTree

#include <iostream>
#include <fstream>
#include <iomanip>
#include <cfloat>
#include <string>
#include "graphType.h"

using namespace std;

class msTreeType : public graphType
{
public:
    void createSpanningGraph();
    void minimalSpanning(int sVertex);
    void printTreeAndWeight();

    msTreeType(int size = 0);
    ~msTreeType();

protected:
    int source;
    double **weights;
    int *edges;
    double *edgeWeights;
};

void msTreeType::createSpanningGraph()
{
    ifstream infile;
    string fileName;

    if (gSize != 0)
        clearGraph();

    cout << "Enter input file name: (e.g., graphFig20-13.txt) ";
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

void msTreeType::minimalSpanning(int sVertex)
{
    int startVertex = sVertex;
    int endVertex = sVertex;
    double minWeight;

    source = sVertex;

    bool *mstv = new bool[gSize];

    for (int j = 0; j < gSize; j++)
    {
        mstv[j] = false;
        edges[j] = source;
        edgeWeights[j] = weights[source][j];
    }

    mstv[source] = true;
    edgeWeights[source] = 0;

    for (int i = 0; i < gSize - 1; i++)
    {
        minWeight = DBL_MAX;

        for (int j = 0; j < gSize; j++)
        {
            if (mstv[j])
            {
                for (int k = 0; k < gSize; k++)
                {
                    if (!mstv[k] && weights[j][k] < minWeight)
                    {
                        endVertex = k;
                        startVertex = j;
                        minWeight = weights[j][k];
                    }
                }
            }
        }

        mstv[endVertex] = true;
        edges[endVertex] = startVertex;
        edgeWeights[endVertex] = minWeight;
    }

    delete [] mstv;
}

void msTreeType::printTreeAndWeight()
{
    double treeWeight = 0;

    cout << "Source Vertex: " << source << endl;
    cout << "Edges    Weight" << endl;

    for (int j = 0; j < gSize; j++)
    {
        if (edges[j] != j)
        {
            treeWeight = treeWeight + edgeWeights[j];
            cout << "(" << edges[j] << ", " << j << ")    "
                 << edgeWeights[j] << endl;
        }
    }

    cout << endl;
    cout << "Minimal Spanning Tree Weight: " << treeWeight << endl;
}

msTreeType::msTreeType(int size)
    : graphType(size)
{
    source = 0;
    weights = new double*[size];

    for (int i = 0; i < size; i++)
        weights[i] = new double[size];

    edges = new int[size];
    edgeWeights = new double[size];
}

msTreeType::~msTreeType()
{
    for (int i = 0; i < maxSize; i++)
        delete [] weights[i];

    delete [] weights;
    delete [] edges;
    delete [] edgeWeights;
}

#endif