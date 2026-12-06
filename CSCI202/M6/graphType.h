// File: graphType.h
#ifndef H_graph
#define H_graph

#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
#include "linkedList.h"
#include "unorderedLinkedList.h"
#include "linkedQueue.h"

using namespace std;

class graphType
{
public:
    bool isEmpty() const;
    void createGraph();
    void createGraph(const string& fileName);
    void clearGraph();
    void printGraph() const;
    void depthFirstTraversal();
    void dftAtVertex(int vertex);
    void breadthFirstTraversal();

    graphType(int size = 0);
    virtual ~graphType();

protected:
    int maxSize;
    int gSize;
    unorderedLinkedList<int> *graph;

private:
    void dft(int v, bool visited[]);
};

bool graphType::isEmpty() const
{
    return (gSize == 0);
}

void graphType::createGraph()
{
    string fileName;

    cout << "Enter input file name, e.g., graphFig20-6.txt: ";
    cin >> fileName;
    cout << endl;

    createGraph(fileName);
}

void graphType::createGraph(const string& fileName)
{
    ifstream infile;

    int index;
    int vertex;
    int adjacentVertex;

    if (gSize != 0)
        clearGraph();

    infile.open(fileName);

    if (!infile)
    {
        cout << "Cannot open input file." << endl;
        return;
    }

    infile >> gSize;

    for (index = 0; index < gSize; index++)
    {
        infile >> vertex;
        infile >> adjacentVertex;

        while (adjacentVertex != -999)
        {
            graph[vertex].insertLast(adjacentVertex);
            infile >> adjacentVertex;
        }
    }

    infile.close();
}

void graphType::clearGraph()
{
    for (int index = 0; index < gSize; index++)
        graph[index].destroyList();

    gSize = 0;
}

void graphType::printGraph() const
{
    for (int index = 0; index < gSize; index++)
    {
        cout << index << " ";
        graph[index].print();
        cout << endl;
    }

    cout << endl;
}

void graphType::depthFirstTraversal()
{
    bool *visited = new bool[gSize];

    for (int index = 0; index < gSize; index++)
        visited[index] = false;

    for (int index = 0; index < gSize; index++)
        if (!visited[index])
            dft(index, visited);

    delete [] visited;
}

void graphType::dft(int v, bool visited[])
{
    visited[v] = true;
    cout << " " << v << " ";

    linkedListIterator<int> graphIt;

    for (graphIt = graph[v].begin(); graphIt != graph[v].end(); ++graphIt)
    {
        int w = *graphIt;
        if (!visited[w])
            dft(w, visited);
    }
}

void graphType::dftAtVertex(int vertex)
{
    if (vertex < 0 || vertex >= gSize)
        return;

    bool *visited = new bool[gSize];

    for (int index = 0; index < gSize; index++)
        visited[index] = false;

    dft(vertex, visited);

    delete [] visited;
}

void graphType::breadthFirstTraversal()
{
    linkedQueueType<int> queue;
    bool *visited = new bool[gSize];

    for (int ind = 0; ind < gSize; ind++)
        visited[ind] = false;

    linkedListIterator<int> graphIt;

    for (int index = 0; index < gSize; index++)
    {
        cout << " [" ;            
        if (!visited[index])
        {
            queue.addQueue(index);
            visited[index] = true;
            cout << " " << index << " ";            

            while (!queue.isEmptyQueue())
            {
                int u = queue.front();
                queue.deleteQueue();

                for (graphIt = graph[u].begin(); graphIt != graph[u].end(); ++graphIt)
                {
                    int w = *graphIt;
                    if (!visited[w])
                    {
                        queue.addQueue(w);
                        visited[w] = true;
                        cout << " " << w << " ";
                    }
                }
            }
        }
        cout << "]" ;
    }

    delete [] visited;
}

graphType::graphType(int size)
{
    maxSize = size;
    gSize = 0;
    graph = (size > 0) ? new unorderedLinkedList<int>[size] : nullptr;
}

graphType::~graphType()
{
    clearGraph();
    delete [] graph;
}

#endif