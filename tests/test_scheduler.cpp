#include "Models.h"
#include "ConflictGraph.h"
#include "Scheduler.h"
#include "IOHandler.h"
#include <cassert>
#include <iostream>
#include <vector>

void testConflictFreeSchedule() {
    std::vector<Course> courses = {
        {0, "CS101", "Intro CS", 30, {1, 2, 3}},
        {1, "CS102", "Data Struct", 30, {2, 3, 4}},
        {2, "MATH1", "Calculus", 40, {1, 5}}
    };
    std::vector<Room> rooms = {
        {0, "Hall_A", 50},
        {1, "Room_B", 35}
    };
    std::vector<TimeSlot> slots = {
        {0, "Mon 09:00"},
        {1, "Mon 14:00"}
    };

    ConflictGraph graph(courses);
    assert(graph.hasConflict(0, 1) == true);
    assert(graph.hasConflict(0, 2) == true);
    assert(graph.hasConflict(1, 2) == false);

    Scheduler scheduler(courses, rooms, slots, graph);
    assert(scheduler.solve() == true);
    assert(IOHandler::validateSchedule(courses, rooms, graph, scheduler.getAssignments()) == true);
    std::cout << "[PASS] testConflictFreeSchedule\n";
}

void testUnsolvableInstance() {
    // 3 mutually conflicting courses, only 2 slots -> impossible
    std::vector<Course> courses = {
        {0, "C1", "C1", 20, {1}},
        {1, "C2", "C2", 20, {1}},
        {2, "C3", "C3", 20, {1}}
    };
    std::vector<Room> rooms = {{0, "R1", 30}, {1, "R2", 30}};
    std::vector<TimeSlot> slots = {{0, "S1"}, {1, "S2"}};

    ConflictGraph graph(courses);
    Scheduler scheduler(courses, rooms, slots, graph);
    assert(scheduler.solve() == false);
    std::cout << "[PASS] testUnsolvableInstance\n";
}

int main() {
    testConflictFreeSchedule();
    testUnsolvableInstance();
    std::cout << "All unit tests passed!\n";
    return 0;
}
