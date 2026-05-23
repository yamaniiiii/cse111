#include "treeMT.h"

#include <utility>

void Tree::insert(int value) {
    /* TODO:
     * Traverse the BST to find the correct insertion point and insert a new
     * node. If there is already a node with that value, nothing needs to be
     * inserted. Use fine-grained locking (lock coupling): as you traverse from
     * parent to child, lock the child's mutex before unlocking the parent's
     * mutex. Don't forget to handle the empty-tree case using the tree-level
     * mutex.
     */
    // locking tree level mutex
    std::unique_lock<std::mutex> parentLock(mutex_);

    if (!root_) {
        root_ = std::make_unique<Node>(value);
        return;
    }

    Node *parent = root_.get();
    parent->mutex.lock();
    parentLock.unlock();

    while (true) {
        if (value == parent->val) {
            parent->mutex.unlock();
            return;
        }
        if (value < parent->val) {
            if (!parent->left) {
                parent->left = std::make_unique<Node>(value);
                parent->mutex.unlock();
                return;
            }
            Node *child = parent->left.get();
            child->mutex.lock();
            parent->mutex.unlock();
            parent = child;
        } else {
            if (!parent->right) {
                parent->right = std::make_unique<Node>(value);
                parent->mutex.unlock();
                return;
        }
        Node *child = parent->right.get();
            child->mutex.lock();
            parent->mutex.unlock();
            parent = child;
        }
    }
}

void Tree::printInOrder(std::ostream &out) const {
    /* TODO: Print the values in sorted order. This function need not be
     * thread-safe. Hint: use the private static helper below.
     */
    printInOrderHelper(root_.get(), out);
}

void Tree::printInOrderHelper(const Node *node, std::ostream &out) {
    /* TODO: Recursive helper for in-order traversal.
     * Print each value followed by a space.
     */
    if (!node) return;
    printInOrderHelper(node->left.get(), out);
    out << node->val << ' ';
    printInOrderHelper(node->right.get(), out);
}

void Tree::clear() {
    /* TODO: Release all resources (nodes) used by the tree. */
    root_.reset();
}
