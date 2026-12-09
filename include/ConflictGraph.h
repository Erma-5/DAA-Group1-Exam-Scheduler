#ifndef CONFLICT_GRAPH_H
#define CONFLICT_GRAPH_H

#include "Models.h"
#include <vector>

class ConflictGraph {
private:
    int numCourses;
    std::vector<std::vector<bool>> conflictMatrix;
    std::vector<std::vector<int>> adjList;

public:
    ConflictGraph() : numCourses(0) {}
    explicit ConflictGraph(const std::vector<Course>& courses);

    bool hasConflict(int courseA, int courseB) const;
    const std::vector<int>& getNeighbors(int courseId) const;
    int getDegree(int courseId) const;
    int size() const { return numCourses; }
};

#endif // CONFLICT_GRAPH_H
