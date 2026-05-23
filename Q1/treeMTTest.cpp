#include "treeMT.h"

#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <stdexcept>
#include <string>
#include <thread>
#include <vector>

namespace {

int parsePositiveInt(const char *raw) {
    const std::string text(raw);
    std::size_t consumed = 0;
    const int value = std::stoi(text, &consumed);
    if (consumed != text.size() || value <= 0) {
        throw std::invalid_argument("expected a positive integer");
    }
    return value;
}

std::vector<std::pair<std::size_t, std::size_t>>
divideWork(std::size_t count, std::size_t workers) {
    std::vector<std::pair<std::size_t, std::size_t>> ranges;
    ranges.reserve(workers);

    const std::size_t chunk = count / workers;
    const std::size_t remainder = count % workers;
    std::size_t start = 0;

    for (std::size_t i = 0; i < workers; ++i) {
        const std::size_t len = chunk + (i < remainder ? 1U : 0U);
        ranges.emplace_back(start, len);
        start += len;
    }

    return ranges;
}

} // namespace

int main(int argc, char *argv[]) {
    if (argc != 3) {
        std::cerr << "Usage: ./treeMTTest n numThreads\n";
        return 1;
    }

    int n = 0;
    int numThreads = 0;

    try {
        n = parsePositiveInt(argv[1]);
        numThreads = parsePositiveInt(argv[2]);
    } catch (const std::exception &) {
        std::cerr << "Usage: ./treeMTTest n numThreads\n";
        return 1;
    }

    Tree tree;

    std::vector<int> numbers(static_cast<std::size_t>(n));
    for (int i = 0; i < n; ++i) {
        numbers[static_cast<std::size_t>(i)] = i;
    }

    for (int i = n - 1; i > 0; --i) {
        int j = std::rand() % (i + 1);
        std::swap(numbers[static_cast<std::size_t>(i)],
                  numbers[static_cast<std::size_t>(j)]);
    }

    std::cout << "Order of the numbers inserted into the tree: \n";
    for (const int value : numbers) {
        std::cout << value << ' ';
    }
    std::cout << '\n';

    const auto ranges =
        divideWork(numbers.size(), static_cast<std::size_t>(numThreads));
    std::vector<std::thread> workers;
    workers.reserve(ranges.size());

    for (const auto &range : ranges) {
        workers.emplace_back(
            [&tree, &numbers, start = range.first, len = range.second]() {
                for (std::size_t i = start; i < start + len; ++i) {
                    tree.insert(numbers[i]);
                }
            });
    }

    for (auto &worker : workers) {
        worker.join();
    }

    std::cout << "In order traversal of the tree: \n";
    tree.printInOrder();
    std::cout << '\n';

    tree.clear();
    return 0;
}
