#include "IOHandler.h"
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>

bool IOHandler::loadDataset(
    const std::string& filepath,
    std::vector<Course>& courses,
    std::vector<Room>& rooms,
    std::vector<TimeSlot>& slots
) {
    std::ifstream in(filepath);
    if (!in.is_open()) {
        std::cerr << "Error: Could not open file " << filepath << "\n";
        return false;
    }

    courses.clear();
    rooms.clear();
    slots.clear();

    std::string line, keyword;
    while (std::getline(in, line)) {
        if (line.empty() || line[0] == '#') continue;
        std::istringstream iss(line);
        iss >> keyword;

        if (keyword == "COURSES") {
            int count = 0;
            iss >> count;
            for (int i = 0; i < count; ++i) {
                while (std::getline(in, line) && (line.empty() || line[0] == '#')) {}
                std::istringstream ciss(line);
                Course c;
                c.id = i;
                ciss >> c.code >> c.enrolledCount;
                c.name = c.code;
                int sid;
                while (ciss >> sid) {
                    c.studentIds.push_back(sid);
                }
                courses.push_back(c);
            }
        } else if (keyword == "ROOMS") {
            int count = 0;
            iss >> count;
            for (int i = 0; i < count; ++i) {
                while (std::getline(in, line) && (line.empty() || line[0] == '#')) {}
                std::istringstream riss(line);
                Room r;
                r.id = i;
                riss >> r.name >> r.capacity;
                rooms.push_back(r);
            }
        } else if (keyword == "SLOTS") {
            int count = 0;
            iss >> count;
            for (int i = 0; i < count; ++i) {
                while (std::getline(in, line) && (line.empty() || line[0] == '#')) {}
                TimeSlot s;
                s.id = i;
                s.label = line;
                slots.push_back(s);
            }
        }
    }
    return true;
}

void IOHandler::printTimetable(
    const std::vector<Course>& courses,
    const std::vector<Room>& rooms,
    const std::vector<TimeSlot>& slots,
    const std::vector<Assignment>& assignments,
    const SolverStats& stats
) {
    std::cout << "\n============================================================\n";
    std::cout << "           EXAM TIMETABLE (BACKTRACKING + MRV + FC)         \n";
    std::cout << "============================================================\n";

    if (!stats.solved) {
        std::cout << "No valid conflict-free timetable found.\n";
    } else {
        std::cout << std::left
                  << std::setw(12) << "Course"
                  << std::setw(10) << "Students"
                  << std::setw(22) << "Time Slot"
                  << std::setw(14) << "Room" << "\n";
        std::cout << "------------------------------------------------------------\n";
        for (const auto& a : assignments) {
            std::cout << std::left
                      << std::setw(12) << courses[a.courseId].code
                      << std::setw(10) << courses[a.courseId].enrolledCount
                      << std::setw(22) << slots[a.slotId].label
                      << std::setw(14) << rooms[a.roomId].name << "\n";
        }
    }

    std::cout << "------------------------------------------------------------\n";
    std::cout << "Nodes Explored : " << stats.nodesExplored << "\n";
    std::cout << "Backtracks     : " << stats.backtracks << "\n";
    std::cout << "Elapsed Time   : " << std::fixed << std::setprecision(3)
              << stats.elapsedMs << " ms\n";
    std::cout << "============================================================\n";
}

bool IOHandler::validateSchedule(
    const std::vector<Course>& courses,
    const std::vector<Room>& rooms,
    const ConflictGraph& graph,
    const std::vector<Assignment>& assignments
) {
    int n = static_cast<int>(assignments.size());
    for (int i = 0; i < n; ++i) {
        if (!assignments[i].assigned) return false;
        if (rooms[assignments[i].roomId].capacity < courses[i].enrolledCount) {
            return false;
        }
        for (int j = i + 1; j < n; ++j) {
            if (assignments[i].slotId == assignments[j].slotId) {
                if (assignments[i].roomId == assignments[j].roomId) return false;
                if (graph.hasConflict(i, j)) return false;
            }
        }
    }
    return true;
}
