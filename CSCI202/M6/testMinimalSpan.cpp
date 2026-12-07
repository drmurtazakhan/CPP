// File: testMinimalSpan.cpp
// compile: g++ -std=c++17 testMinimalSpan.cpp minimalSpanTreeType.h graphType.h unorderedLinkedList.h -o testMinimalSpan.exe

// run: ./testMinimalSpan.exe

#include <iostream>
#include "minimalSpanTreeType.h"

using namespace std;

int main()
{
    msTreeType spanTree(10);
    int sourceVertex = 0;

    spanTree.createSpanningGraph();
    cout << "Enter source vertex: ";
    cin >> sourceVertex;
    cout << endl;

    spanTree.minimalSpanning(sourceVertex);
    spanTree.printTreeAndWeight();

    return 0;
}