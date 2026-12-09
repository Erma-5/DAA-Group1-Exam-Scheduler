#ifndef IO_HANDLER_H
#define IO_HANDLER_H

#include "Models.h"
#include "ConflictGraph.h"
#include "Scheduler.h"
#include <string>
#include <vector>

class IOHandler {
public:
    static bool loadDataset(
        const std::string& filepath,
        std::vector<Course>& courses,
        std::vector<Room>& rooms,
        std::vector<TimeSlot>& slots
    );

    static void printTimetable(
        const std::vector<Course>& courses,
        const std::vector<Room>& rooms,
        const std::vector<TimeSlot>& slots,
        const std::vector<Assignment>& assignments,
        const SolverStats& stats
    );

    static bool validateSchedule(
        const std::vector<Course>& courses,
        const std::vector<Room>& rooms,
        const ConflictGraph& graph,
        const std::vector<Assignment>& assignments
    );
};

#endif // IO_HANDLER_H
