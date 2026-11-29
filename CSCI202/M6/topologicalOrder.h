// File: topologicalOrder.h
#ifndef H_topologicalOrder
#define H_topologicalOrder

#include <iostream>
#include <iomanip>
#include "graphType.h"

using namespace std;

class topologicalOrderType : public graphType
{
public:
    void bfTopOrder();
    topologicalOrderType(int size = 0);
};

void topologicalOrderType::bfTopOrder()
{
    linkedQueueType<int> queue;

    int *topologicalOrder = new int[gSize];
    int topIndex = 0;

    linkedListIterator<int> graphIt;

    int *predCount = new int[gSize];

    for (int ind = 0; ind < gSize; ind++)
        predCount[ind] = 0;

    for (int ind = 0; ind < gSize; ind++)
    {
        for (graphIt = graph[ind].begin(); graphIt != graph[ind].end(); ++graphIt)
        {
            int w = *graphIt;
            predCount[w]++;
        }
    }

    for (int ind = 0; ind < gSize; ind++)
    {
        if (predCount[ind] == 0)
            queue.addQueue(ind);
    }

    while (!queue.isEmptyQueue())
    {
        int u = queue.front();
        queue.deleteQueue();
        topologicalOrder[topIndex++] = u;

        for (graphIt = graph[u].begin(); graphIt != graph[u].end(); ++graphIt)
        {
            int w = *graphIt;
            predCount[w]--;
            if (predCount[w] == 0)
                queue.addQueue(w);
        }
    }

    for (int ind = 0; ind < gSize; ind++)
        cout << topologicalOrder[ind] << " ";

    cout << endl;

    delete [] topologicalOrder;
    delete [] predCount;
}

topologicalOrderType::topologicalOrderType(int size)
    : graphType(size)
{
}

#endif