#include <algorithm>
#include <iostream>
#include <ranges>
#include <vector>
#include <unordered_map>

enum class Waypoint {
    red, orange, yellow, green, blue, violet
};

static const std::string programSource =
    #include "input.txt"
;

static auto assemble(const std::string& source) {
    std::vector<Waypoint> output;
    output.reserve(source.length());

    for (const auto c : source)
        switch (c) {
            case ('r'): output.push_back(Waypoint::red); break;
            case ('o'): output.push_back(Waypoint::orange); break;
            case ('y'): output.push_back(Waypoint::yellow); break;
            case ('g'): output.push_back(Waypoint::green); break;
            case ('b'): output.push_back(Waypoint::blue); break;
            case ('v'): output.push_back(Waypoint::violet); break;
            default: throw std::logic_error("Ill formed program source");
        }

    return output;
}

using TransformTable = std::unordered_map<Waypoint, unsigned>;
using FullTransformTable = std::unordered_map<Waypoint, TransformTable>;

static auto constructFullTransformTable(const std::vector<Waypoint>& trackLayout) {
    FullTransformTable fullTransformTable;

    for (auto startingWaypoint : trackLayout) {
        unsigned startPosition = 0;
        while (trackLayout[startPosition] != startingWaypoint) startPosition++;

        for (auto targetWaypoint : trackLayout) {
            auto& stepCount = fullTransformTable[startingWaypoint][targetWaypoint];
            stepCount = 0;
            do {
                stepCount++;
            } while (trackLayout[(startPosition + stepCount) % trackLayout.size()] != targetWaypoint);
        }

    }

    return fullTransformTable;
}

static unsigned runProgram(const std::vector<Waypoint>& program, const FullTransformTable& transformTable) {
    Waypoint programState = Waypoint::red;
    unsigned stepCount = 0;

    for (auto& instruction : program) {
        stepCount += transformTable.at(programState).at(instruction);
        programState = instruction;
    }

    return stepCount;
}

class InstructionPool {
public:
    auto popFurthest(Waypoint state, const FullTransformTable& transformTable) {
        std::pair<Waypoint, unsigned> action = {Waypoint::red, 0};

        const auto& availableActions = transformTable.at(state);
        for (auto& [instruction, number] : instructionStore) {
            if (number > 0 && availableActions.at(instruction) > action.second) {
                action.first = instruction;
                action.second = availableActions.at(instruction);
            }
        }

        instructionStore.at(action.first)--;

        return action;
    }

    InstructionPool(const std::vector<Waypoint>& program) {
        for (auto& instruction : program) {
            if (!instructionStore.contains(instruction)) instructionStore.insert({instruction, 0});

            instructionStore[instruction]++;
        }
    }

private:
    std::unordered_map<Waypoint, unsigned> instructionStore;
};

static unsigned findMaxDistWithPool(InstructionPool instructionPool, const FullTransformTable& fullTransformTable) {
    Waypoint state = Waypoint::red;
    unsigned stepsTaken = 0;
    unsigned distanceTraveled = 0;

    do {
        auto result = instructionPool.popFurthest(state, fullTransformTable);
        state = result.first;
        stepsTaken = result.second;
        distanceTraveled += stepsTaken;
    } while (stepsTaken != 0);

    return distanceTraveled;
}


int main() {
    std::vector trackLayout = {
        Waypoint::red, Waypoint::orange, Waypoint::yellow, Waypoint::green, Waypoint::blue, Waypoint::violet
    };

    auto program = assemble(programSource);
    auto fullTransformTable = constructFullTransformTable(trackLayout);
    InstructionPool instructionPool(program);

    std::cout << "Part 1: " << runProgram(program, fullTransformTable) << std::endl;
    std::cout << "Part 2: " << findMaxDistWithPool(instructionPool, fullTransformTable) << std::endl;
}