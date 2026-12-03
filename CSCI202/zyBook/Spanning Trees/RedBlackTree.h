#ifndef REDBLACKTREE_H
#define REDBLACKTREE_H

#include <iostream>
#include <string>
#include "RBTNode.h"

class RedBlackTree {
private:
   RBTNode* root;

   // ================= helpers =================
   static void DeleteSubtree(RBTNode* node) {
      if (node) {
         DeleteSubtree(node->GetLeft());
         DeleteSubtree(node->GetRight());
         delete node;
      }
   }

   bool IsNonNullAndRed(RBTNode* node) const {
      if (node == nullptr) {
         return false;
      }
      return node->IsRed();
   }

   bool IsNullOrBlack(RBTNode* node) const {
      if (node == nullptr) {
         return true;
      }
      return node->IsBlack();
   }

   // ================= rotations (14.6) =================
   void RotateLeft(RBTNode* node) {
      // Get the right child's left child
      RBTNode* rightLeftChild = node->GetRight()->GetLeft();

      // Step 1 - the right child moves up to the node's position.
      // node is detached from the tree and reattached later.
      if (node->GetParent()) {
         node->GetParent()->ReplaceChild(node, node->GetRight());
      }
      else { // node is root
         root = node->GetRight();
         root->SetParentToNull();
      }
      // Step 2 - node becomes the left child of the node's right child,
      // temporarily detaching rightLeftChild from the tree
      node->GetRight()->SetLeft(node);

      // Step 3 - rightLeftChild is reattached as node's right child
      node->SetRight(rightLeftChild);
   }

   void RotateRight(RBTNode* node) {
      RBTNode* leftRightChild = node->GetLeft()->GetRight();
      if (node->GetParent()) {
         node->GetParent()->ReplaceChild(node, node->GetLeft());
      }
      else {
         root = node->GetLeft();
         root->SetParentToNull();
      }
      node->GetLeft()->SetRight(node);
      node->SetLeft(leftRightChild);
   }

   // ================= insertion balance (14.7) =================
   void InsertionBalance(RBTNode* node) {
      if (node->GetParent() == nullptr) {
         node->SetColor(RBTNode::BLACK_COLOR);
         return;
      }
      if (node->GetParent()->IsBlack()) {
         return;
      }

      RBTNode* parent = node->GetParent();
      RBTNode* grandparent = node->GetGrandparent();
      RBTNode* uncle = node->GetUncle();
      if (uncle && uncle->IsRed()) {
         uncle->SetColor(RBTNode::BLACK_COLOR);
         parent->SetColor(RBTNode::BLACK_COLOR);
         grandparent->SetColor(RBTNode::RED_COLOR);
         InsertionBalance(grandparent);
         return;
      }
      if (node == parent->GetRight() &&
          parent == grandparent->GetLeft()) {
         RotateLeft(parent);
         node = parent;
         parent = node->GetParent();
      }
      else if (node == parent->GetLeft() &&
               parent == grandparent->GetRight()) {
         RotateRight(parent);
         node = parent;
         parent = node->GetParent();
      }
      parent->SetColor(RBTNode::BLACK_COLOR);
      grandparent->SetColor(RBTNode::RED_COLOR);
      if (node == parent->GetLeft()) {
         RotateRight(grandparent);
      }
      else {
         RotateLeft(grandparent);
      }
   }

   // ================= removal preparation (14.8) =================
   bool TryCase1(RBTNode* node) {
      if (node->IsRed() || node->GetParent() == nullptr) {
         return true;
      }
      return false; // not case 1
   }

   bool TryCase2(RBTNode* node, RBTNode* sibling) {
      if (sibling->IsRed()) {
         node->GetParent()->SetColor(RBTNode::RED_COLOR);
         sibling->SetColor(RBTNode::BLACK_COLOR);
         if (node == node->GetParent()->GetLeft()) {
            RotateLeft(node->GetParent());
         }
         else {
            RotateRight(node->GetParent());
         }
         return true;
      }
      return false; // not case 2
   }

   bool TryCase3(RBTNode* node, RBTNode* sibling) {
      if (node->GetParent()->IsBlack() && sibling->AreBothChildrenBlack()) {
         sibling->SetColor(RBTNode::RED_COLOR);
         PrepareForRemoval(node->GetParent());
         return true;
      }
      return false; // not case 3
   }

   bool TryCase4(RBTNode* node, RBTNode* sibling) {
      if (node->GetParent()->IsRed() && sibling->AreBothChildrenBlack()) {
         node->GetParent()->SetColor(RBTNode::BLACK_COLOR);
         sibling->SetColor(RBTNode::RED_COLOR);
         return true;
      }
      return false; // not case 4
   }

   bool TryCase5(RBTNode* node, RBTNode* sibling) {
      if (IsNonNullAndRed(sibling->GetLeft())) {
         if (IsNullOrBlack(sibling->GetRight())) {
            if (node == node->GetParent()->GetLeft()) {
               sibling->SetColor(RBTNode::RED_COLOR);
               sibling->GetLeft()->SetColor(RBTNode::BLACK_COLOR);
               RotateRight(sibling);
               return true;
            }
         }
      }
      return false; // not case 5
   }

   bool TryCase6(RBTNode* node, RBTNode* sibling) {
      if (IsNullOrBlack(sibling->GetLeft())) {
         if (IsNonNullAndRed(sibling->GetRight())) {
            if (node == node->GetParent()->GetRight()) {
               sibling->SetColor(RBTNode::RED_COLOR);
               sibling->GetRight()->SetColor(RBTNode::BLACK_COLOR);
               RotateLeft(sibling);
               return true;
            }
         }
      }
      return false; // not case 6
   }

   void PrepareForRemoval(RBTNode* node) {
      if (TryCase1(node)) {
         return;
      }
      RBTNode* sibling = node->GetSibling();
      if (TryCase2(node, sibling)) {
         sibling = node->GetSibling();
      }
      if (TryCase3(node, sibling)) {
         return;
      }
      if (TryCase4(node, sibling)) {
         return;
      }
      if (TryCase5(node, sibling)) {
         sibling = node->GetSibling();
      }
      if (TryCase6(node, sibling)) {
         sibling = node->GetSibling();
      }
      sibling->SetColor(node->GetParent()->GetColor());
      node->GetParent()->SetColor(RBTNode::BLACK_COLOR);
      if (node == node->GetParent()->GetLeft()) {
         sibling->GetRight()->SetColor(RBTNode::BLACK_COLOR);
         RotateLeft(node->GetParent());
      }
      else {
         sibling->GetLeft()->SetColor(RBTNode::BLACK_COLOR);
         RotateRight(node->GetParent());
      }
   }

   // Standard BST removal (no recoloring). Deletes the node holding key.
   void BSTRemove(int key) {
      RBTNode* node = Search(key);
      if (node == nullptr) {
         return;
      }
      if (node->GetLeft() && node->GetRight()) {
         RBTNode* pred = node->GetPredecessor();
         int predKey = pred->GetKey();
         BSTRemove(predKey);
         node->SetKey(predKey);
         return;
      }
      RBTNode* child = node->GetLeft() ? node->GetLeft() : node->GetRight();
      if (node->GetParent()) {
         node->GetParent()->ReplaceChild(node, child);
      }
      else {
         root = child;
         if (root) {
            root->SetParentToNull();
         }
      }
      delete node;
   }

   // ----- printing / checking helpers -----
   void PrintNode(std::ostream& os, RBTNode* node, int depth,
                  const std::string& sep) const {
      if (node == nullptr) {
         return;
      }
      PrintNode(os, node->GetRight(), depth + 1, sep);
      os << std::string(depth * 6, ' ') << node->GetKey()
         << (node->IsRed() ? "(R)" : "(B)") << sep;
      PrintNode(os, node->GetLeft(), depth + 1, sep);
   }

   // Returns black height, or -1 if a requirement is violated.
   int CheckNode(RBTNode* node, int lo, int hi, bool hasLo, bool hasHi) const {
      if (node == nullptr) {
         return 1; // null leaf counts as one black node
      }
      if (hasLo && node->GetKey() <= lo) return -1;   // BST order
      if (hasHi && node->GetKey() >= hi) return -1;
      if (node->IsRed()) {
         if ((node->GetLeft() && node->GetLeft()->IsRed()) ||
             (node->GetRight() && node->GetRight()->IsRed())) return -1;
      }
      if (node->GetLeft() && node->GetLeft()->GetParent() != node) return -1;
      if (node->GetRight() && node->GetRight()->GetParent() != node) return -1;
      int l = CheckNode(node->GetLeft(), lo, node->GetKey(), hasLo, true);
      int r = CheckNode(node->GetRight(), node->GetKey(), hi, true, hasHi);
      if (l < 0 || r < 0 || l != r) return -1;
      return l + (node->IsBlack() ? 1 : 0);
   }

public:
   RedBlackTree() : root(nullptr) { }
   ~RedBlackTree() { DeleteSubtree(root); }
   RedBlackTree(const RedBlackTree&) = delete;
   RedBlackTree& operator=(const RedBlackTree&) = delete;

   RBTNode* GetRoot() const { return root; }

   RBTNode* Search(int key) const {
      RBTNode* current = root;
      while (current) {
         if (key == current->GetKey()) {
            return current;
         }
         else if (key < current->GetKey()) {
            current = current->GetLeft();
         }
         else {
            current = current->GetRight();
         }
      }
      return nullptr;
   }

   bool Contains(int key) const { return Search(key) != nullptr; }

   // ================= insertion (14.7) =================
   void InsertNode(RBTNode* node) {
      // Begin with normal BST insertion
      if (root == nullptr) {
         root = node;
      }
      else {
         RBTNode* currentNode = root;
         while (currentNode) {
            if (node->GetKey() < currentNode->GetKey()) {
               if (currentNode->GetLeft() == nullptr) {
                  currentNode->SetLeft(node);
                  break;
               }
               else {
                  currentNode = currentNode->GetLeft();
               }
            }
            else {
               if (currentNode->GetRight() == nullptr) {
                  currentNode->SetRight(node);
                  break;
               }
               else {
                  currentNode = currentNode->GetRight();
               }
            }
         }
      }
      // Color the node red, then balance
      node->SetColor(RBTNode::RED_COLOR);
      InsertionBalance(node);
   }

   bool InsertKey(int key) {
      if (Contains(key)) {
         return false;
      }
      RBTNode* newNode = new RBTNode(key, nullptr, true);
      InsertNode(newNode);
      return true;
   }

   // ================= removal (14.8) =================
   bool RemoveKey(int key) {
      RBTNode* node = Search(key);
      if (node) {
         RemoveNode(node);
         return true;
      }
      return false;
   }

   void RemoveNode(RBTNode* node) {
      if (node->GetLeft() && node->GetRight()) {
         RBTNode* predecessorNode = node->GetPredecessor();
         int predecessorKey = predecessorNode->GetKey();
         RemoveNode(predecessorNode);
         node->SetKey(predecessorKey);
         return;
      }
      if (node->IsBlack()) {
         PrepareForRemoval(node);
      }
      BSTRemove(node->GetKey());
      if (root && root->IsRed()) {
         root->SetColor(RBTNode::BLACK_COLOR);
      }
   }

   // ================= printing / validation =================
   // Prints the tree sideways (right subtree on top), one node per line.
   void PrintTree(std::ostream& os, const std::string& separator = "\n") const {
      if (root == nullptr) {
         os << "(empty tree)" << separator;
         return;
      }
      PrintNode(os, root, 0, separator);
   }

   // True if all red-black requirements and BST ordering hold.
   bool IsValid() const {
      if (root == nullptr) return true;
      if (root->IsRed() || root->GetParent() != nullptr) return false;
      return CheckNode(root, 0, 0, false, false) >= 0;
   }
};

#endif
