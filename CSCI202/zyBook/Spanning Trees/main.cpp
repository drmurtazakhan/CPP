#include <iostream>
#include <string>
#include <vector>
#include <cstdlib>
#include <ctime>
#include "RedBlackTree.h"
using namespace std;

int main() {
   // Declare keys to insert and keys to subsequently remove
   vector<int> keysToInsert = { 10, 20, 5, 22, 15, 47, 19, 3, 12, 18 };
   vector<int> keysToRemove = {
      12, // Removing 12 causes a right rotation at node 10
      20,
      30  // 30 is not in the tree, so RemoveKey() will return false
   };

   bool showTreeAfterEachInsertion = false;

   // Create an empty RedBlackTree
   RedBlackTree tree;

   // Insert keys
   for (int key : keysToInsert) {
      tree.InsertKey(key);
      if (showTreeAfterEachInsertion) {
         cout << "Tree after inserting " << key << ":" << endl;
         tree.PrintTree(cout, "\n");
         cout << endl;
      }
   }

   // Print the tree after all inserts are complete.
   cout << "Tree after initial insertions (tree is sideways, root at left,"
        << " R = red, B = black):" << endl;
   tree.PrintTree(cout, "\n");
   cout << "Valid red-black tree? " << (tree.IsValid() ? "yes" : "NO") << endl << endl;

   // Remove keys
   for (int key : keysToRemove) {
      if (tree.RemoveKey(key)) {
         cout << "Removed key " << key << ":" << endl;
         tree.PrintTree(cout);
         cout << "Valid red-black tree? " << (tree.IsValid() ? "yes" : "NO") << endl << endl;
      }
      else {
         cout << "Failed to remove key " << key << " (not found)" << endl;
      }
   }

   // ---- Random stress test: validates the tree after every operation ----
   cout << endl << "Running random stress test..." << endl;
   srand(12345);
   RedBlackTree big;
   vector<int> present;
   bool ok = true;
   for (int i = 0; i < 20000 && ok; i++) {
      int key = rand() % 500;
      if (rand() % 2 == 0) {
         if (big.InsertKey(key)) present.push_back(key);
      }
      else {
         bool removed = big.RemoveKey(key);
         for (size_t j = 0; j < present.size(); j++) {
            if (present[j] == key) {
               present.erase(present.begin() + j);
               if (!removed) ok = false;
               break;
            }
         }
      }
      if (!big.IsValid()) ok = false;
   }
   for (size_t j = 0; j < present.size() && ok; j++) {
      if (!big.Contains(present[j])) ok = false;
   }
   cout << (ok ? "Stress test PASSED (tree stayed a valid red-black tree)."
                : "Stress test FAILED.") << endl;
   return 0;
}
