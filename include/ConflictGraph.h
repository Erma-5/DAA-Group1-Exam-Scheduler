#include "ConflictGraph.h"
#include <unordered_set>

ConflictGraph::ConflictGraph(const std::vector<Course>& courses)
    : numCourses(static_cast<int>(courses.size())),
      conflictMatrix(numCourses, std::vector<bool>(numCourses, false)),
      adjList(numCourses) {
    for (int i = 0; i < numCourses; ++i) {
        std::unordered_set<int> studentsI(courses[i].studentIds.begin(), courses[i].studentIds.end());
        for (int j = i + 1; j < numCourses; ++j) {
            bool shared = false;
            for (int sid : courses[j].studentIds) {
                if (studentsI.count(sid)) {
                    shared = true;
                    break;
                }
            }
            if (shared) {
                conflictMatrix[i][j] = true;
                conflictMatrix[j][i] = true;
                adjList[i].push_back(j);
                adjList[j].push_back(i);
            }
        }
    }
}

bool ConflictGraph::hasConflict(int courseA, int courseB) const {
    if (courseA < 0 || courseA >= numCourses || courseB < 0 || courseB >= numCourses) {
        return false;
    }
    return conflictMatrix[courseA][courseB];
}

const std::vector<int>& ConflictGraph::getNeighbors(int courseId) const {
    return adjList[courseId];
}

int ConflictGraph::getDegree(int courseId) const {
    return static_cast<int>(adjList[courseId].size());
}
