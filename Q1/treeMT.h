#ifndef TREE_MT_H
#define TREE_MT_H

#include <iostream>
#include <memory>
#include <mutex>
#include <ostream>

class Tree {
  public:
    Tree() = default;
    ~Tree() = default;
    Tree(const Tree &) = delete;
    Tree &operator=(const Tree &) = delete;
    Tree(Tree &&) = delete;
    Tree &operator=(Tree &&) = delete;

    void insert(int value);
    void printInOrder(std::ostream &out = std::cout) const;
    void clear();

  private:
    struct Node {
        explicit Node(int value) : val(value) {}

        int val;
        std::unique_ptr<Node> left;
        std::unique_ptr<Node> right;
        std::mutex mutex;
    };

    static void printInOrderHelper(const Node *node, std::ostream &out);

    std::unique_ptr<Node> root_;
    std::mutex mutex_;
};

#endif
