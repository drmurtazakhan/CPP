#ifndef RBTNODE_H
#define RBTNODE_H

// Node of a red-black tree (zyBooks 14.6 - 14.8)
class RBTNode {
public:
   enum Color { RED_COLOR, BLACK_COLOR };

private:
   int key;
   RBTNode* parent;
   RBTNode* left;
   RBTNode* right;
   Color color;

public:
   RBTNode(int nodeKey, RBTNode* parentNode, bool isRed,
      RBTNode* leftChild = nullptr, RBTNode* rightChild = nullptr) {
      key = nodeKey;
      parent = parentNode;
      left = leftChild;
      right = rightChild;
      color = isRed ? Color::RED_COLOR : Color::BLACK_COLOR;
   }

   // ----- getters -----
   int GetKey() const { return key; }
   RBTNode* GetParent() const { return parent; }
   RBTNode* GetLeft() const { return left; }
   RBTNode* GetRight() const { return right; }
   Color GetColor() const { return color; }

   // ----- setters -----
   void SetKey(int newKey) { key = newKey; }
   void SetColor(Color newColor) { color = newColor; }
   void SetParentToNull() { parent = nullptr; }

   bool IsRed() const { return color == Color::RED_COLOR; }
   bool IsBlack() const { return color == Color::BLACK_COLOR; }

   // Replaces one of this node's children with a new child
   bool ReplaceChild(RBTNode* currentChild, RBTNode* newChild) {
      if (left == currentChild) {
         SetLeft(newChild);
         return true;
      }
      else if (right == currentChild) {
         SetRight(newChild);
         return true;
      }
      return false;
   }

   // Reassigns this node's left child with the new child. If non-null, the
   // new left child's parent is assigned with a pointer to this node.
   void SetLeft(RBTNode* newChild) {
      left = newChild;
      if (left) {
         left->parent = this;
      }
   }

   // Reassigns this node's right child with the new child. If non-null, the
   // new right child's parent is assigned with a pointer to this node.
   void SetRight(RBTNode* newChild) {
      right = newChild;
      if (right) {
         right->parent = this;
      }
   }

   // ----- insertion utilities (14.7) -----
   RBTNode* GetGrandparent() const {
      if (parent == nullptr) {
         return nullptr;
      }
      return parent->parent;
   }

   RBTNode* GetUncle() const {
      RBTNode* grandparent = GetGrandparent();
      if (grandparent == nullptr) {
         return nullptr;
      }
      if (grandparent->left == parent) {
         return grandparent->right;
      }
      return grandparent->left;
   }

   // ----- removal utilities (14.8) -----
   RBTNode* GetSibling() const {
      if (parent) {
         if (this == parent->left) {
            return parent->right;
         }
         return parent->left;
      }
      return nullptr;
   }

   // Node must have a non-null left child
   RBTNode* GetPredecessor() const {
      RBTNode* node = left;
      while (node->right) {
         node = node->right;
      }
      return node;
   }

   // A null child is considered black
   bool AreBothChildrenBlack() const {
      if (left && left->IsRed()) {
         return false;
      }
      if (right && right->IsRed()) {
         return false;
      }
      return true;
   }
};

#endif
