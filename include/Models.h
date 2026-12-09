```
#ifndef MODELS_H
#define MODELS_H

#include<string>
#include<vector>
struct Course { 
int id; std::
string code; std::
string name;
int enrolledCount; 
std::vector<int> studentIds;
};


struct Room { 
int id; 
std::
string name; 
int capacity; 
}; 
struct TimeSlot {
int id; 
std::string label; 
}; 
struct SlotRoom { 
int slotId; 
int roomId; 
bool operator==(const SlotRoom&amp; other) const { 
return slotId == other.slotId &amp;&amp; roomId == other.roomId; 
} 
};
struct Assignment { 
int courseId = -1; 
int slotId = -1; int roomId = -1; 
bool assigned = false; 
}; 
#endif // MODELS\_H
