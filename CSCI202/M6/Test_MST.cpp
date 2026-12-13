// compile: g++ -std=c++17 Test_MST.cpp minimalSpanTreeType.h graphType.h unorderedLinkedList.h -o Test_MST.exe

// run: ./Test_MST.exe

#include <iostream>
#include "minimalSpanTreeType.h"

using namespace std;

int main()
{
    msTreeType spanTree(10);
    int sourceVertex = 0;

    // Prompts for input file name (e.g., graphFig20-13.txt)
    spanTree.createSpanningGraph();
    cout << "Enter source vertex: ";
    cin >> sourceVertex;
    cout << endl;

    spanTree.minimalSpanning(sourceVertex);
    spanTree.printTreeAndWeight();

    return 0;
}