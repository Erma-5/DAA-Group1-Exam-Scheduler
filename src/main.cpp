#include "Models.h"
#include "ConflictGraph.h"
#include "Scheduler.h"
#include "IOHandler.h"
#include <iostream>
#include <string>
#include <vector>

int main(int argc, char* argv[]) {
    std::string filepath = (argc > 1) ? argv[1] : "data/small_test.txt";

    std::vector<Course> courses;
    std::vector<Room> rooms;
    std::vector<TimeSlot> slots;

    if (!IOHandler::loadDataset(filepath, courses, rooms, slots)) {
        return 1;
    }

    ConflictGraph graph(courses);
    Scheduler scheduler(courses, rooms, slots, graph);
    scheduler.solve();

    IOHandler::printTimetable(
        courses,
        rooms,
        slots,
        scheduler.getAssignments(),
        scheduler.getStats()
    );

    if (scheduler.getStats().solved) {
        bool valid = IOHandler::validateSchedule(
            courses, rooms, graph, scheduler.getAssignments()
        );
        std::cout << "Validation: " << (valid ? "PASSED (Conflict-Free)" : "FAILED") << "\n";
    }

    return 0;
}
