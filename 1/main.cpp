#include <algorithm>
#include <iostream>
#include <ranges>
#include <vector>
#include <unordered_map>

namespace {
    struct IntContainer {
        IntContainer() : v(0) {}
        int v;
    };

    enum class ModeOfOperation {
        Many, Few
    };
}


int main() {
    constexpr int numIds = 3;
    ModeOfOperation mode = ModeOfOperation::Few;

    std::unordered_map<int, IntContainer> nmap;

    int inputID;
    while (std::cin >> inputID)
        nmap[inputID].v++;

    std::vector<std::pair<int, IntContainer>> sortedOccList;
    sortedOccList.reserve(nmap.size());
    for (const auto& [idNumber, occ] : nmap) sortedOccList.emplace_back(idNumber, occ);

    std::ranges::partial_sort(sortedOccList.begin(), sortedOccList.begin() + numIds, sortedOccList.end(),
        [mode](const auto& a, const auto& b) {
            switch (mode) {
                case ModeOfOperation::Many:
                    return a.second.v > b.second.v;

                case ModeOfOperation::Few:
                default:
                    return a.second.v < b.second.v;
            }
        });


    int total = 1;
    for (int i = 0; i < numIds; i++) total *= sortedOccList[i].first;

    std::cout << total << std::endl;
}