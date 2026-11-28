#include "level.h"
#include <fstream>
using namespace std;

bool loadBuildingMap(const char* filename, char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR-1], char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM], int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR]) {
ifstream in_file(filename);
if (!in_file.is_open()) 
{
return false;
}

for (int f = 0;f<NUM_FLOORS; f++) 
{
for (int c = 0; c<ROOMS_PER_FLOOR-1; c++) 
{
horizontalConn[f][c] = CONN_NONE;
}
for (int r = 0; r<ROOMS_PER_FLOOR; r++) 
{
entityCounts[f][r] = 0;
for (int e = 0; e<MAX_ENTITIES_PER_ROOM; e++) {
roomEntities[f][r][e] = ENT_NONE;
}
}
}

for (int f = 0; f<NUM_FLOORS; f++) {
for (int c = 0; c<ROOMS_PER_FLOOR-1; c++) 
{
char ch;
if (!(in_file >> ch)) {
in_file.close();
return false;
}
if (ch== '.') 
{
horizontalConn[f][c] = CONN_NONE;
} 
else 
{
horizontalConn[f][c] = ch;
}
}
}

int floor_idx;
int room_idx;
char symbol;
while (in_file >> floor_idx >> room_idx >> symbol) {
if (floor_idx>= 0 && floor_idx<NUM_FLOORS && room_idx>= 0 && room_idx<ROOMS_PER_FLOOR) 
{
int count = entityCounts[floor_idx][room_idx];
if (count<MAX_ENTITIES_PER_ROOM) 
{
roomEntities[floor_idx][room_idx][count] = symbol;
entityCounts[floor_idx][room_idx] = count + 1;
}
}
}

in_file.close();
return true;
}
