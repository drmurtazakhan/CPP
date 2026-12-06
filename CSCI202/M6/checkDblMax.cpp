// File: checkDblMax.cpp
// compile: g++ checkDblMax.cpp -o checkDblMax.exe
// to run: ./checkDblMax.exe

#include <iostream>
#include <iomanip>
#include <cfloat>
#include <limits>

using namespace std;

int main()
{
    cout << setprecision(17);
    cout << "DBL_MAX:                       " << DBL_MAX << endl;
    cout << "numeric_limits<double>::max:   "
         << numeric_limits<double>::max() << endl;

    return 0;
}